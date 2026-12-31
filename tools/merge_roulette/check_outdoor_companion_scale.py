"""Release guard for the user-approved outdoor companion pixel calibration."""
from pathlib import Path
import re

ROOT=Path(__file__).resolve().parents[2]

def check(header,caller):
    compact=lambda value:re.sub(r'\s+','',re.sub(r'//[^\n]*','',value))
    h=compact(header);c=compact(caller)
    assert 'PixelsPerSourcePixel=54.f/60.f;' in h,'Outdoor companion calibration changed; explicit size approval is required'
    assert 'returnPixelsPerSourcePixel*viewportScale;' in h,'Outdoor scale must depend only on viewport scale'
    assert all(word not in h for word in ('NativeArtworkScale','CrewCardZoom','InteriorHeight')),'Outdoor scale depends on another presentation domain'
    assert 'returnOutdoorCompanionScale::zoom(l.scale)*campCrewPresentationReferenceHeight();' in c,'Legacy adapter no longer cancels catalog units'
    assert 'constfloatz=height/campCrewPresentationReferenceHeight()*WorldActorScale::Multiplier;' in c,'Draw adapter must apply the shared world multiplier exactly once'
    assert '(departing?campBoardActorHeight(l,63,campCrewPresentationReferenceHeight()):campOutdoorCrewHeight(l))*b.size' in c,'Idle yard path bypasses the fixed outdoor scale'

if __name__=='__main__':
    check((ROOT/'Classes/OutdoorCompanionScale.h').read_text(encoding='utf-8-sig'),
          (ROOT/'Classes/PortraitLobbyCamp.inc').read_text(encoding='utf-8-sig'))
    print('PASS outdoor companion base calibration with shared world actor multiplier; independent of card/catalog scale')
