"""Expand the entire authored campaign into explicit enemies and boss flags."""
from pathlib import Path
import json,re
ROOT=Path(__file__).resolve().parents[2]
TUNING=ROOT/'content/adventure-encounter-tuning.json'

def generate():
    cfg=json.loads(TUNING.read_text(encoding='utf-8'))
    assert cfg['encounter_reference_count']==15
    profiles=cfg['encounter_profiles']
    for length in (3,5,12,15):
        for field in ('health_pct','attack_pct'):
            values=profiles[str(length)][field]
            assert len(values)==length and values[0]==100 and values[-1]==profiles['15'][field][-1]
            assert all(isinstance(v,int) and 1<=v<=1000 for v in values)
            assert all(a<b for a,b in zip(values,values[1:]))
    source=(ROOT/'Classes/Def/EnemyDef.h').read_text(encoding='utf-8-sig')
    source=re.sub(r'//[^\n]*','',source).split('typedef enum _enemyDef {',1)[1].split('}',1)[0]
    ids={};value=-1
    for token in source.split(','):
        token=token.strip()
        if not token:continue
        if '=' in token:
            name,expr=map(str.strip,token.split('=',1))
            if not expr.lstrip('-').isdigit():break
            value=int(expr)
        else:name=token;value+=1
        ids[name]=value
    roster=(ROOT/'Classes/Data/RegionCombatRoster.h').read_text(encoding='utf-8-sig')
    names=re.findall(r'\{\{([^}]+)\},\{([^}]+)\}\}',roster)
    regions=[([ids[x.strip()] for x in a.split(',')],[ids[x.strip()] for x in b.split(',')]) for a,b in names]
    assert len(regions)==15
    basic=[('SNAIL','TREE'),('SLING','BOAR'),('LIZARD','JELLYFISH'),('SLIME','SPIDER'),('SLING','BOAR'),('FLAME','BOAR'),('SNOWMAN','SLIME'),('LIGHTNING','THUNDER'),('FAIRY','CIRCLE'),('SPIDER','SKELETON'),('GHOST','SKELETON'),('BOAR','SPIDER'),('GHOST','SKELETON'),('SKELETON','KNIGHT'),('CIRCLE','CRYSTAL')]
    ordinary_species={ids['ENEMY_'+n] for pair in basic for n in pair}
    reverse={v:k for k,v in ids.items()};stages=[];rows=[]
    for stage in range(1500):
        region,local=divmod(stage,100)
        count=cfg['first_stage_lengths'][stage] if stage<5 else cfg['later_stage_lengths'][(stage-5)%len(cfg['later_stage_lengths'])]
        hard=stage>=5 and (stage-5)%2==0
        difficulty=1 if hard else 0
        hp=(100+25*stage) if stage<5 else (190+12*(stage-5))*(cfg['hard_health_pct'] if hard else cfg['easy_health_pct'])//100
        attack=(20+4*stage) if stage<5 else (40+3*(stage-5))*(cfg['hard_attack_pct'] if hard else cfg['easy_attack_pct'])//100
        hp=round(hp*1.17**region);attack=round(attack*1.17**region)
        override=cfg['stage_overrides'].get(str(stage+1),{})
        hp=max(1,round(hp*override.get('health_pct',100)/100));attack=max(1,round(attack*override.get('attack_pct',100)/100))
        attack=max(1,attack*cfg.get('monster_attack_pct',100)//100)
        bosses={count-1} if count in (3,5) else {count//3-1,2*count//3-1,count-1}
        pair=[ids['ENEMY_'+n] for n in basic[region]];waves=[];cpp=[]
        for wave in range(count):
            boss=wave in bosses
            members=1 if stage<5 or wave==0 else 1+(stage+wave)%min(3,2+stage//12)
            npc=pair[(stage+wave)//2%2]
            if stage==0:npc=ids['ENEMY_TREE'] if wave==2 else ids['ENEMY_SNAIL']
            if boss:
                npc+=51 # Authored upper-colour identity, never a material repaint.
                if wave==count-1 and local in (9,24,49,74,99):
                    npc=regions[region][1][2 if local==99 else 1 if local==49 else 0]
                base=3+(npc-3)%51
                # Large/native object-generating bosses keep all component slots.
                if base>=ids['ENEMY_FROG'] or base not in ordinary_species or region%10==4:members=1
                elif stage<5:members=1
                else:members=1+(stage+wave)%3
            entries=[{'npc':npc,'name':reverse.get(npc,str(npc)),'boss':boss}]
            for seat in range(1,members):
                n=pair[(stage+wave+seat)%2];entries.append({'npc':n,'name':reverse[n],'boss':False})
            # Explicit authored data only: short stages use their own full-span profile.
            health_pct=profiles[str(count)]['health_pct'][wave]
            attack_pct=profiles[str(count)]['attack_pct'][wave]
            waves.append({'encounter':wave+1,'health_pct':health_pct,'attack_pct':attack_pct,'members':entries})
            actors=[x['npc'] for x in entries]+[-1]*(3-len(entries))
            cpp.append('{%d,%d,{%s},%d,%d}'%(members,1 if boss else 0,','.join(map(str,actors)),health_pct,attack_pct))
        stages.append({'stage':stage+1,'region':region+1,'difficulty':'hard' if hard else 'easy','ordinary_health':hp,'ordinary_attack':attack,'boss_multiplier':5,'encounters':waves})
        cpp+=['{}']*(15-count)
        rows.append('{%d,%d,%d,%d,{%s}}'%(count,difficulty,hp,attack,','.join(cpp)))
    data={'revision':cfg['revision'],'stage_count':len(stages),'stages':stages}
    def update(path,text):
        if not path.exists() or path.read_text(encoding='utf-8')!=text:path.write_text(text,encoding='utf-8')
    update(ROOT/'content/adventure-encounters.json',json.dumps(data,ensure_ascii=False,indent=2)+'\n')
    header='''// Generated by tools/balance/build_adventure_encounters.py. Do not edit.
#pragma once
#include <algorithm>
namespace CampaignEncounters {
enum { MaxWaves=15, MaxMembers=3, BossMultiplier=5 };
struct Wave {int count=0,bossMask=0;int npc[3]={-1,-1,-1};int healthPct=100,attackPct=100;};
struct Stage {int count=0,difficulty=0;long long health=0,attack=0;Wave waves[15];};
inline const Stage& at(int index){
 static const Stage stages[1500]={
'''+',\n'.join(rows)+'''
 };return stages[std::max(0,std::min(1499,index))];
}
inline bool boss(const Stage& s,int wave,int member=0){return wave>=0&&wave<s.count&&member>=0&&member<s.waves[wave].count&&(s.waves[wave].bossMask&(1<<member));}
inline long long health(const Stage& s,int wave,int member){if(wave<0||wave>=s.count||member<0||member>=s.waves[wave].count)return 0;return std::max(1LL,s.health*s.waves[wave].healthPct/100)*(boss(s,wave,member)?BossMultiplier:1);}
inline long long attack(const Stage& s,int wave,int member){if(wave<0||wave>=s.count||member<0||member>=s.waves[wave].count)return 0;return std::max(1LL,s.attack*s.waves[wave].attackPct/100)*(boss(s,wave,member)?BossMultiplier:1);}
inline long long healthBudget(const Stage& s,int wave){long long total=0;if(wave>=0&&wave<s.count)for(int m=0;m<s.waves[wave].count;++m)total+=health(s,wave,m);return total;}
}
'''
    update(ROOT/'Classes/Data/AdventureEncounters.h',header)
    print('PASS expanded 1500 variable-length stages with explicit member boss flags')
if __name__=='__main__':generate()
