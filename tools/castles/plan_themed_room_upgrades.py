"""Use the original activity-led facility brief, not generic machinery tiers."""
from pathlib import Path
import json
import sys

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'output/castle-room-facilities-20261227'
sys.path.insert(0, str(Path(__file__).parent))
import export_interior_parts as rooms

THEMES = {
 'crystal_power': ['a new central crystal condenser with copper energy collectors',
                   'a paired crystal resonator installation with coupled violet crystals',
                   'a complete prism converter with stabilizer crystals and energy-routing console',
                   'a suspended crystal-core containment installation with linked energy banks',
                   'a complete advanced crystal power station with central core, side resonators and integrated storage cells'],
 'food': ['raised grain/rice and vegetable growing beds',
          'a clearly blue fish-farming pond with visible orange fish, retaining crops',
          'a real chicken coop with visible white chickens and eggs alongside crops and fish',
          'a clearly visible brown-and-white dairy COW in a proper stall alongside growing crops and fish',
          'a complete integrated living farm with dairy COW, clear fish tank, chicken nest and tiered lush crops; all actual productive subjects recognizable'],
 'recovery': ['comfortable private sleeping alcoves with real bedding', 'a new medicinal herbal bath and resting alcove',
              'a complete bathing-and-recovery suite with soaking tub and treatment bed', 'a luxurious sauna/spa recovery room with bath, daybed and towels',
              'a complete premium wellness suite with large carved bath, restful canopy bed and herbal treatment station'],
 'dining': ['a proper communal dining installation with filled dishes and service counter', 'a bakery and newly built food-serving buffet with breads and tables',
            'a complete banquet hall with roast dishes, long communal table and warm kitchen hearth', 'a royal dining salon with a new grand banquet island and fine meal service',
            'a full gourmet feast pavilion with distinct multi-course food display, elegant dining alcoves and integrated chef service'],
 'forge': ['blade-forging hearth with newly made swords and quenching trough', 'an integrated heavy metal press producing armor plates and weapon heads',
           'a powered hammer smithy with visible spearheads, blades and metal billets', 'a master foundry with large casting molds and elite equipment under manufacture',
           'an elaborate grandmaster weapon workshop with a major new enclosed forge, precision workstations and a clear exceptional weapon being crafted'],
 'armory': ['organized large shield and spear display racks', 'a new full armored suit and fitting stand with shield display',
            'a heavy armor and crossbow outfitting installation with distinct equipment silhouettes', 'an elite armament fitting room with multiple full equipment sets and a secure gear cabinet',
            'a complete royal arsenal with a distinctive centerpiece full suit, grand shield display and beautifully built equipment-fitting niches'],
 'training': ['a built-in sword-practice dummy and archery target installation', 'a new archery training range with large targets and bow stands',
              'a sparring ring with articulated sword-training apparatus', 'an elite obstacle and combat practice course with weapon drill stations',
              'a complete advanced tactical training arena with distinct duel rig, archery lane and command exercise station'],
 'alchemy': ['an herbal preparation and potion-brewing station, visible plants and bottles', 'a large glass-and-copper distillery with colorful liquids and reagent trays',
             'a botanical alchemy conservatory with rare plants, potion vats and glass retorts', 'a master apothecary with new multi-vessel chemical experiment installation and real ingredients',
             'a complete advanced synthesis laboratory with distinctive connected glass reaction chambers, specimens and finished potions; not a generic glowing reactor'],
 'magic': ['a rune study table and visible magical herb specimens', 'a new crystal resonance experiment frame with scrolls and specimens',
           'a contained elemental research installation with distinct physical experiment objects', 'a master enchanting workshop with item-inscription frame and reagent cabinets',
           'a grand magical research room with new elaborate ritual experiment apparatus, contained specimens and real research activity'],
 'power': ['a substantial enclosed boiler and functional connected drive shaft', 'a new multi-cylinder piston engine and pressure reservoir',
           'a full steam-turbine drive installation with flywheel and visible gears', 'a complete integrated power plant with multiple engine banks and mechanical control board',
           'an advanced compact power station with a fundamentally new large generator architecture, energy storage and refined controls; no food props'],
 'library': ['a complete book cabinet and new map-reading station', 'a newly built circular archive carousel with scroll storage',
             'a scholarly library with tall organized shelves, reading desks and globe', 'a grand research archive with tiered book galleries and a large illuminated atlas station',
             'a complete royal knowledge archive with a distinctive central celestial globe, beautifully integrated book alcoves and scholarly research instruments'],
 'storage': ['organized dedicated grain silos and material compartments', 'large reinforced cargo cabinets with distinct barrels and stacked supply bins',
             'an integrated logistics installation with cargo hoist, goods racks and visible supplies', 'a new heavy secured vault with large safe door and treasure/material storage niches',
             'a complete high-capacity royal logistics vault with substantial central secure chest installation, organized goods handling and refined cabinets'],
 'lift': ['a reinforced cargo cage with crate and rope hoist', 'an iron cargo lift with visible pulley block and bundled goods',
          'a powered freight lift with new geared winch and cargo trolley', 'a finely built heavy freight elevator with counterweights and enclosed cage',
          'an elaborate high-capacity cargo lift with decorated reinforced cage, refined winch and visible goods; original shaft, opening and floor remain fixed'],
 'entry': ['reinforced original door/stair furnishings and a proper lantern/guard niche', 'a new heraldic guard checkpoint beside the original door/stairs',
           'a substantial ornamental reinforced gate mechanism beside the same door/stairs', 'a royal guard installation with heraldic shields and lanterns beside the same opening',
           'a beautifully ornamented elite guard entry with fine carved brackets, heavy fittings and banners; original door shape and every stair tread stay fixed'],
 'astronomy': ['a mounted brass telescope and star chart workstation', 'a new large geared celestial orrery with clear planet globes',
               'a dual-telescope observation installation with chart plotting desk', 'a grand astronomical instrument chamber with large armillary sphere and detailed celestial models',
               'a complete elite observatory with distinctive precision telescope assembly, multi-ring orrery and fine sky-mapping instruments'],
 'office': ['a functional strategy desk with large physical maps and flags', 'a new terrain model war table with castle miniatures',
            'a complete command installation with tactical map wall and plotting table', 'a grand council chamber with broad relief-map table and heraldic command fixtures',
            'a complete royal command suite with a newly built raised strategic diorama installation, council seats and refined map galleries'],
 'trade': ['a working trade desk with goods samples and balance scales', 'an appraisal counter with jewels, coin sorting and ledgers',
           'a merchant exchange installation with a large weighing station and visible traded goods', 'a royal treasury/accounting office with secured coin storage and fine appraisal instruments',
           'a complete grand trading house with distinct exchange counter, precious-goods display and beautifully built counting apparatus'],
 'theatre': ['a music stage with large piano and practical new performance set', 'a new grand pipe-organ stage with bold organ pipes',
             'an orchestral performance stage with instrument sections and set scenery', 'a complete royal opera performance set with ornate balconies INSIDE the unchanged outer arch',
             'a spectacular elaborate grand performance installation with layered stage scenery, orchestra pit and fine stage mechanisms; no changes to exterior theatre structure'],
 'aquarium': ['a large coral habitat with diverse visible fish schools', 'a new turtle-and-seagrass marine habitat with visible turtles and fish',
              'a ray-and-reef exhibition with large clearly readable rays, fish and coral', 'a complete marine conservatory with distinct shark/ray habitat and aquatic plant galleries',
              'a magnificent marine research aquarium with large readable marine creatures, structured reef habitats and advanced water-filtration facilities'],
 'gallery': ['an arranged painting exhibition with distinct large artworks', 'a new sculpture exhibition with a prominent full sculpture and art frames',
             'an archaeological relic gallery with large carved artifact displays', 'a royal art museum installation with a new centerpiece sculpture and curated painting gallery',
             'a complete grand museum with a distinct monumental artistic centerpiece, rare artifacts and finely built illuminated exhibition niches'],
 'royal': ['an elaborate council table and heraldic seat installation', 'a new sovereign throne dais and audience furnishings',
           'a complete royal council chamber with carved throne and grand strategy table', 'a luxurious royal reception suite with a new raised audience dais and refined ceremonial furnishings',
           'a complete magnificent sovereign chamber with an ornate grand throne installation, refined ceremonial objects and richly built audience alcoves'],
}


def topic(name):
    if '수정' in name and '동력' in name: return 'crystal_power'
    if name in ('주방', '재배실'): return 'food'
    if name in ('식당', '연회실'): return 'dining'
    if name == '침실': return 'recovery'
    if name == '무기고': return 'armory'
    if name in ('대장간', '제련 작업실', '용광로'): return 'forge'
    if name.startswith('연금'): return 'alchemy'
    if name == '마법 실험실': return 'magic'
    if '동력' in name or name in ('용광로', '보일러실', '증기 기관실', '증기 제어실'): return 'power'
    if '서고' in name: return 'library'
    if name == '훈련실': return 'training'
    if name == '승강기': return 'lift'
    if name == '창고': return 'storage'
    if name in ('성문', '계단실', '현관'): return 'entry'
    if name.startswith('천문'): return 'astronomy'
    if name in ('지휘실', '지도실'): return 'office'
    if name == '회계실': return 'trade'
    if name == '극장': return 'theatre'
    if name == '수족관': return 'aquarium'
    if name == '미술관': return 'gallery'
    if name == '왕실': return 'royal'
    raise ValueError(name)


def build():
    OUT.mkdir(parents=True, exist_ok=True)
    common = ('Edit target image1 is the ORIGINAL CURRENT GAME CASTLE. Image2 is the prior approved FARM PROGRESSION: use its ACTIVITY-LED progression principle, not its room frame or layout. '
              'Create a production 3-column by 2-row sheet of SIX whole copies of image1 castle on pure black background, no labels/text. Top-left exact original base; top-middle upgrade1; top-right upgrade2; bottom-left upgrade3; bottom-middle upgrade4; bottom-right upgrade5. '
              'LOCK original exterior roof, walls, columns, floor rims, stairs, windows, room locations and castle silhouette in all six frames. Change ONLY the equipment and productive contents inside each existing open room. '
              'USER CORRECTION: each room needs a strong CORE SUBJECT and must develop WHAT HAPPENS THERE. Not simply more chairs, more machines, recolors, gold trim or a universal blue crystal at the end. New productive subjects, new room-specific facilities and clear large silhouettes must replace the old contents. '
              'FOOD facilities in particular must visibly grow actual grain/vegetables, breed visible fish, house visible chickens and ultimately visible dairy cows: actual LIVING FARM CONTENT, not cooking pots or grain bags beside a furnace. '
              'Only apply a listed theme INSIDE its specified room; never replace alchemy with library or steam power with food. Large clear core subjects readable at ordinary mobile lobby distance, rich but not cluttered. '
              'Keep the exact original chunky hand-painted matte game style, warm muted colors and dark contours. No futuristic pods, no generic giant crystal reactors, no characters; animals are required in FARM and AQUARIUM rooms. '
              'CANNONS, if visible, keep the original weapon type and silhouette; upgrades for weapons/doors/stairs are tasteful increasingly ornate fittings and decoration, never a different weapon or relocated architecture. '
              'Keep all core subjects INSIDE the back-wall furnishing envelope, ABOVE the unchanged original walking floor: animals, fish ponds and key machinery must not be painted on the foreground floor rim or across the lower protected boundary. Leave the front walking lane clear. '
              'Each room specification gives FIVE successive upgraded contents. Coordinates below refer to normalized original castle image and must remain fixed. ')
    result = []
    for c, entries in enumerate(rooms.ROOMS, 1):
        from PIL import Image
        with Image.open(ROOT / 'asset_library/production' / rooms.source_name(c)) as im:
            aspect = im.height / im.width
        specs = []
        for r, (name, x0, y0, x1, y1) in enumerate(entries):
            kind = topic(name)
            specs.append({'room': r, 'name': name, 'theme': kind,
                          'bounds': [round(x0/400, 3), round(y0/(400*aspect), 3), round(x1/400, 3), round(y1/(400*aspect), 3)],
                          'upgrades': THEMES[kind]})
        prompt = common + '\n' + '\n'.join(f'Room {s["room"]}, theme {s["theme"]}, fixed bounds {s["bounds"]}: ' + ' -> '.join(s['upgrades']) + '.' for s in specs)
        if c < 13:
            prompt += '\nThis is an early/middle medieval castle: NO glowing crystal technology; develop actual function, living subjects and craftsmanship using wood, stone, copper and iron.'
        result.append({'castle': c, 'source': 'asset_library/production/' + rooms.source_name(c), 'rooms': specs, 'prompt': prompt})
    path = OUT / 'themed-art-plan.json'
    path.write_text(json.dumps({'principle': 'Activity-led core subjects, food diversity, cannon decoration only', 'prior_references': ['content/castles/four_facilities.json', 'content/castles/four_facility_upgrade_stages.json', 'content/castles/modular_v5/food_room/farm_6stage_clear_walkway.png'], 'castles': result}, ensure_ascii=False, indent=2), encoding='utf8')
    print(f'Planned {len(result)} castles / {sum(len(c["rooms"]) for c in result)} room-specific themed progressions.')


if __name__ == '__main__':
    build()
