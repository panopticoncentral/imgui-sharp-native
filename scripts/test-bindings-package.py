#!/usr/bin/env python3
"""Verify packaged sources, opt-in compilation, and downstream source isolation."""
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import xml.etree.ElementTree as ET
from xml.sax.saxutils import escape
import zipfile

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('package', type=Path, help='Packed ImguiSharp.Redist .nupkg')
args = parser.parse_args()
package = args.package.resolve()
root = Path(__file__).resolve().parents[1]
names = {'Native.cs', 'Native.Utf8.cs', 'Native.Layouts.cs', 'Enums.cs'}
with zipfile.ZipFile(package) as archive:
    for name in names:
        if archive.read('bindings/' + name) != (root / 'bindings' / name).read_bytes():
            raise SystemExit(f'Packaged {name} does not match the tested binding sources.')
    archive.getinfo('build/ImguiSharp.Redist.targets')
    metadata = ET.fromstring(archive.read('ImguiSharp.Redist.nuspec'))
    namespace = {'n': metadata.tag.split('}')[0].lstrip('{')}
    version = metadata.find('n:metadata/n:version', namespace).text

with tempfile.TemporaryDirectory(prefix='imgui-bindings-package-') as directory:
    work = Path(directory)
    feed = work / 'feed'
    feed.mkdir()
    shutil.copy2(package, feed / package.name)
    env = dict(os.environ, NUGET_PACKAGES=str(work / 'packages'))

    def run(*command):
        result = subprocess.run(command, cwd=work, env=env, text=True,
                                stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        if result.returncode:
            raise SystemExit(result.stdout)
        return result.stdout

    def project(name, properties='', items='', source=''):
        path = work / name
        path.mkdir()
        (path / f'{name}.csproj').write_text(f'''<Project Sdk="Microsoft.NET.Sdk">
  <PropertyGroup>
    <TargetFramework>net10.0</TargetFramework>
    <TreatWarningsAsErrors>true</TreatWarningsAsErrors>
    {properties}
  </PropertyGroup>
  <ItemGroup>{items}</ItemGroup>
</Project>
''')
        (path / 'Program.cs').write_text(source)
        return path / f'{name}.csproj'

    reference = f'<PackageReference Include="ImguiSharp.Redist" Version="{escape(version)}" />'
    enabled = project('Enabled', '''<AllowUnsafeBlocks>true</AllowUnsafeBlocks>
    <Nullable>enable</Nullable>
    <GenerateDocumentationFile>true</GenerateDocumentationFile>
    <ImguiSharpIncludeBindings>true</ImguiSharpIncludeBindings>''', reference,
                      '''using SdlSharp.ImGui;
/// <summary>Smoke test for opt-in binding compilation.</summary>
public static class BindingProbe
{
    /// <summary>Verifies public enum compilation.</summary>
    public static int Value => (int)BackendFlags.HasGamepad;
    /// <summary>Verifies ABI validator compilation.</summary>
    public static void Validate() => Native.ValidateAbi();
}
''')
    disabled = project('Disabled', items=reference)
    downstream = project('Downstream', '<OutputType>Exe</OutputType>',
                         '<ProjectReference Include="../Enabled/Enabled.csproj" />',
                         '''using SdlSharp.ImGui;
if ((int)BackendFlags.HasGamepad != BindingProbe.Value)
    throw new System.Exception("Unexpected enum value.");
''')
    for path in (enabled, disabled, downstream):
        # Clear machine/user feeds: the isolated test only needs the package
        # under test and the .NET SDK's built-in framework references.
        print(run('dotnet', 'restore', str(path), '--source', str(feed),
                  '-p:NuGetAudit=false'), end='')
        print(run('dotnet', 'build', str(path), '--no-restore', '-c', 'Release',
                  '-m:1', '-p:UseSharedCompilation=false'), end='')
        items = json.loads(run('dotnet', 'msbuild', str(path), '-nologo', '-getItem:Compile'))
        sources = [Path(item['FullPath']) for item in items['Items']['Compile']
                   if Path(item['FullPath']).parent.name == 'bindings']
        expected = names if path == enabled else set()
        if len(sources) != len(expected) or {source.name for source in sources} != expected:
            raise SystemExit(f'{path.stem}: unexpected binding sources: {sources}')
    print(run('dotnet', str(downstream.parent / 'bin/Release/net10.0/Downstream.dll')), end='')
print('Packaged bindings compile once; direct and transitive consumers remain source-free.')
