"""Resolve reviewed hero calls to existing IDs and authored native hit budgets.

The hit budget weights the TOTAL payload; actual contact count only divides it.
No enemy HP, desired kill count, wallet or entitlement enters this calculation.
"""
import argparse
import csv
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def read(name):
    path = ROOT/'content'/name
    lines = path.read_text(encoding='utf-8-sig').splitlines()
    comments = [line for line in lines if line.startswith('#')]
    reader = csv.DictReader((line for line in lines if line and not line.startswith('#')), delimiter='\t')
    return path, comments, reader.fieldnames, list(reader)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--write', action='store_true')
    args = parser.parse_args()
    crew_file = read('crew.tsv')
    skill_file = read('skill.tsv')
    crews = {int(row['id']): row for row in crew_file[3]}
    skills = {row['enum_name']: row for row in skill_file[3]}
    trees = {int(row['crew']): row for row in read('merge_tree.tsv')[3]}
    calls = read('crew_skill_loadout.tsv')[3]
    seen = set()
    generated = ['#pragma once', '// Generated from content/crew_skill_loadout.tsv.',
                 'namespace CrewHeroCalls {',
                 'struct Call {int crew,hero,star,request,native;};',
                 'static const Call Calls[]={']
    for call in calls:
        c, hero, star = (int(call[key]) for key in ('crew', 'hero', 'star'))
        assert c not in seen
        seen.add(c)
        assert int(trees[c]['hero']) == hero and int(trees[c]['star']) == star
        native, reference = skills[call['native_skill']], skills[call['reference_skill']]
        assert native['kind'] == reference['kind'] == 'ACTIVE'
        # ACTIVE ownership comes from immutable ID bands, not spelling aliases.
        for skill in (native, reference):
            identifier = int(skill['id'])
            assert (0 if identifier < 30 else 1 if identifier < 60 else 2) == hero
        slot = 1 if star <= 2 else 2 if star <= 4 else 3
        wrapper_name = crews[c]['skill3'].rsplit('SKILL', 1)[0]+'SKILL'+str(slot)
        wrapper = skills[wrapper_name]
        crews[c]['skill'+str(slot)] = wrapper_name
        wrapper.update(kind='HEROSKILL', hit_max='0', host_obj=('ROBIN', 'DIANA', 'MAXX')[hero],
                       hero_type=('ROBIN', 'DIANA', 'MAXX')[hero], hero_skill=call['native_skill'],
                       attack_type=native['attack_type'], bullet_obj='0',
                       icon=native['icon'], icon_kind='ICONKIND_SKILL')
        hits, base = int(native['hit_max']), int(reference['hit_max'])
        assert hits > 0 and base > 0
        wrapper['dmg_pct'] = str((100*hits+base//2)//base)
        generated.append(' {'+','.join((str(c),str(hero),str(star),wrapper_name,call['native_skill']))+'},')
    changed = []
    for path, comments, fields, rows in (crew_file, skill_file):
        text = '\n'.join(comments+['\t'.join(fields)]+['\t'.join(row[key] for key in fields) for row in rows])+'\n'
        if path.read_text(encoding='utf-8-sig') != text:
            changed.append(path.name)
            if args.write:
                path.write_text(text, encoding='utf-8')
    generated += ['};', '}']
    header = ROOT/'Classes/Data/CrewHeroCalls.h'
    text = '\n'.join(generated)+'\n'
    if not header.exists() or header.read_text(encoding='utf-8') != text:
        changed.append(header.name)
        if args.write:
            header.write_text(text, encoding='utf-8')
    if changed and not args.write:
        raise SystemExit('Stale hero-call tables: '+', '.join(changed))
    print(f'PASS {len(calls)} reviewed hero callers; existing IDs; native total-hit budgets; '+('updated '+', '.join(changed) if changed else 'tables current'))


if __name__ == '__main__':
    main()
