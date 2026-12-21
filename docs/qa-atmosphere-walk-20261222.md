# Atmosphere sample rail registration and walking

The sample placed a management thumbnail below the rail and selected neutral
companion poses throughout travel. Runtime fix scope: `Classes/AtmosphereSample.inc`.

Use the existing lobby ground helper at both phone aspect ratios. Keep the sample
castle's existing source-pixel zoom, but register its wheel contact against the
same native rail elevation used by the backdrop. Remove the vertical hull bob,
which detached wheels from the track. Heroes and companions keep their existing
scales and walking-lane baseline. Companions 0 and 2 use `crewWalkMotion` during
the 8–22 second travel interval and resume neutral animation when parked.

Native QA requires distinct authored walking frames for each companion, plus
the existing seven screenshots, three decoded music cues, seven effects, replay,
close cleanup and unchanged semantic account snapshot. Continuous F2P stays stopped.

Before: `output/swamp-atmosphere-20261221/1797860967371396900/`.
After: `output/swamp-atmosphere-20261221/1797870788694020300/`.
Build/scope evidence: `output/atmosphere-walk-20261222/`.
