#!/usr/bin/env python3
"""Check compiled ImGui namespace overload coverage and mirrored enum values.
Object ownership/field semantics require regression tests and review; this check
covers the mechanically verifiable portion of the public surface.
"""
import argparse
import json
import os
from pathlib import Path
import subprocess
import sys

root = Path(__file__).resolve().parents[1]
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--clang', default=os.environ.get('CLANGXX', 'clang++'))
a = p.parse_args()
ast = json.loads(subprocess.check_output([
    a.clang, '-std=c++11', '-DIMGUI_SHARP_EXPORT', '-DIMGUI_DISABLE_OBSOLETE_FUNCTIONS',
    '-D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH',
    '-I'+str(root/'third_party/imgui'), '-Xclang', '-ast-dump=json', '-fsyntax-only',
    str(root/'src/imgui_sharp.cpp')], text=True))
nodes = {}; scope = {}; wrappers = []; functions = []
def walk(n, parents=()):
    if 'id' in n: nodes[n['id']] = n; scope[n['id']] = parents
    name = n.get('name', '')
    if n.get('kind') == 'FunctionDecl':
        if name.startswith('IGSharp_') and any(c['kind']=='CompoundStmt' for c in n.get('inner', [])): wrappers.append(n)
        if parents == ('ImGui',) and not n.get('variadic') and 'va_list' not in n['type']['qualType']: functions.append(n)
    if n.get('kind') in ('NamespaceDecl','CXXRecordDecl') and name: parents += (name,)
    for c in n.get('inner', []): walk(c, parents)
walk(ast)
references = set()
def refs(n):
    if n.get('kind')=='DeclRefExpr': references.add(n.get('referencedDecl',{}).get('id'))
    for c in n.get('inner', []): refs(c)
for n in wrappers: refs(n)
# Declarations and definitions refer to different IDs; follow redeclaration chains.
changed = True
while changed:
    before = len(references)
    for id,n in nodes.items():
        previous = n.get('previousDecl')
        if previous and (id in references or previous in references): references.update((id,previous))
    changed = len(references) != before
missing = sorted(set(n['name']+' '+n['type']['qualType'] for n in functions if n['id'] not in references))
values = {}
def constant(n):
    if n.get('kind')=='ConstantExpr' and 'value' in n: return int(n['value'])
    for c in n.get('inner', []):
        value = constant(c)
        if value is not None: return value
for n in nodes.values():
    if n.get('kind')!='EnumDecl': continue
    previous = -1
    for c in n.get('inner', []):
        if c.get('kind')!='EnumConstantDecl': continue
        value = constant(c); previous = previous+1 if value is None else value
        values[c['name']] = previous
# Intentionally omitted internal implementation flags, not user API.
internal = {'ImGuiTableFlags_SizingMask_', 'ImGuiTableColumnFlags_WidthMask_',
    'ImGuiTableColumnFlags_IndentMask_', 'ImGuiTableColumnFlags_StatusMask_',
    'ImGuiTableColumnFlags_NoDirectResize_', 'ImGuiMultiSelectFlags_CheckboxMode_',
    'ImFontFlags_ImplicitRefSize'}
matched = 0
for name,value in values.items():
    if not name.startswith(('ImGui','ImDraw','ImFont','ImTexture')) or name in internal: continue
    target = 'IGSharp_'+name.removeprefix('ImGui').removeprefix('Im')
    if target not in values: missing.append('enum '+name)
    elif values[target] != value: missing.append(f'enum value {name}: {value} != {values[target]}')
    else: matched += 1
if missing: sys.exit('Uncovered or mismatched public API:\n'+'\n'.join(missing))
print(f'{len(set((n["name"],n["type"]["qualType"]) for n in functions))} namespace signatures covered; {matched} enum constants match')
