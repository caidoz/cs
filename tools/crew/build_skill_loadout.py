"""Resolve ordered hero calls to existing IDs and 2.5x total-damage tiers.

The tier budget weights the TOTAL payload; actual contact count only divides it.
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
    for hero, count in ((0,7),(1,6),(2,6)):
        assert sorted(int(c['rank']) for c in calls if int(c['hero'])==hero)==list(range(1,count+1))
    assert [int(c['crew']) for c in calls if c['native_skill']=='SKILL_ROBIN12']==[61]
    seen = set()
    generated = ['#pragma once', '// Generated from content/crew_skill_loadout.tsv.',
                 'namespace CrewHeroCalls {',
                 'struct Call {int crew,hero,star,rank,request,native;};',
                 'static const Call Calls[]={']
    for call in calls:
        c, hero, star, rank = (int(call[key]) for key in ('crew', 'hero', 'star', 'rank'))
        assert 1 <= rank <= 7
        assert c not in seen
        seen.add(c)
        assert int(trees[c]['hero']) == hero and int(trees[c]['star']) == star
        native = skills[call['native_skill']]
        assert native['kind'] == 'ACTIVE'
        # ACTIVE ownership comes from immutable ID bands, not spelling aliases.
        for skill in (native,):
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
        denominator = 2**(rank-1)
        wrapper['dmg_pct'] = str((100*5**(rank-1)+denominator//2)//denominator)
        generated.append(' {'+','.join((str(c),str(hero),str(star),str(rank),wrapper_name,call['native_skill']))+'},')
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
    ranks = {int(call['crew']):int(call['rank']) for call in calls}
    tiers = ROOT/'Classes/Data/CrewHeroCallTiers.h'
    text = ('#pragma once\n// Generated from content/crew_skill_loadout.tsv.\n'
            'namespace CrewHeroCallTiers {\nstatic const unsigned char Rank[64]={'
            +','.join(str(ranks.get(c,0)) for c in range(64))+'};\n'
            'inline bool contains(int c){return c>=0&&c<64&&Rank[c]>0;}\n}\n')
    if not tiers.exists() or tiers.read_text(encoding='utf-8') != text:
        changed.append(tiers.name)
        if args.write:
            tiers.write_text(text, encoding='utf-8')
    if changed and not args.write:
        raise SystemExit('Stale hero-call tables: '+', '.join(changed))
    print(f'PASS {len(calls)} reviewed hero callers; existing IDs; 2.5x total-damage tiers; '+('updated '+', '.join(changed) if changed else 'tables current'))


if __name__ == '__main__':
    main()
