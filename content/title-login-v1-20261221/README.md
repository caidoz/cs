# Official English sign-in buttons

Selected final PNGs are unchanged official provider assets. Both labels and marks
are baked into the provider artwork; no AI-generated or hand-drawn brand marks,
font replacements, recolors, outlines or nonuniform scaling.

Google: https://developers.google.com/identity/branding-guidelines
Download: https://developers.google.com/static/identity/images/signin-assets.zip
Selected Light / Show text Yes / Shape Square / PNG @4x, both Android+Web and iOS.

Apple: https://developer.apple.com/design/human-interface-guidelines/sign-in-with-apple
Official generator documentation:
https://developer.apple.com/documentation/signinwithapple/incorporating-sign-in-with-apple-into-other-platforms
Center-aligned white buttons, border enabled, radius 4, en_US, scale 4;
180x40 for Android/Web and 188x44 for iOS, matching Google's source aspect.
Exact query URLs and original hashes are in provenance.json.

Source downloads and ZIP remain outside runtime in
asset_library/work/title-login-20261221. Only four selected finals were promoted
through tools/assets/runtime_assets.py. The allowlist includes flat runtime names
login-apple-web-en.png, login-google-web-en.png, login-apple-ios-en.png and
login-google-ios-en.png. Lossless staging preserves exact RGBA pixels.

Shared renderer: UiAction::SignInProvider in UiButtonControls.inc. It preserves
source aspect, uses antialias filtering, keeps Apple and Google equally prominent,
and owns the same painted/input face. Guest uses a neutral shared surface.
Provider availability and authenticated callbacks remain authoritative. Brand
assets identify the provider; their marks remain the providers' property.
