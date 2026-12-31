# Calm lobby heroes

The resting hero was always marked as walking after its initial delay. In multi-hero arrangements its patrol radius was only six logical pixels, causing frequent reversals. Walking also emitted native running dust at the ordinary clock rate.

PortraitLobbyCamp.inc now ends each hero approach at its own seat and returns walking=false after arrival. Native neutral animation remains active. Other owned heroes already at their seats rest immediately. Resting walks no longer produce running dust; departure running uses its original path and dust. Companion patrol, actor size, combat and onboarding actions are unchanged. The prior single-target body barrier and elder attack replacement are included in this build.

Native 640x1408 and 640x1069 reviews pass: smooth approach bounded by 32 logical pixels/second, neutral pose after arrival, identical settled position at 20 and 40 seconds. Actual native captures and logs are under output/hero-lobby-rest-20261228. The timestamp fixtures sample the actual render path; they are not a continuous recording. Continuous ordinary-lobby regression is additionally recorded in calm.log. All reviews use isolated accounts; the ongoing F2P account is untouched.
