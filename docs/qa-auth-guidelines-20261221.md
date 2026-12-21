# Authentication review alignment ? 2026-12-21

Scope: user-requested current Apple/Google login review guidance, including the
English title login already approved. No new Facebook/Kakao integration, production
deployment, provider-console changes or continuous F2P testing.

Primary guidance checked on 2026-12-21:
- https://developer.apple.com/app-store/review/guidelines/ (4.8 and 5.1.1(v))
- https://developer.apple.com/design/human-interface-guidelines/sign-in-with-apple
- https://developers.google.com/identity/branding-guidelines
- https://developers.google.com/identity/protocols/oauth2/policies
- https://support.google.com/googleplay/android-developer/answer/13327111
- https://developer.apple.com/help/app-review/guideline-reference/5-1-1-account-deletion

Changes:
- Full official provider art is unchanged, with natural aspect and no recoloring.
  Apple/Google/Guest have equal face dimensions on each platform.
- iOS 44pt PNG art renders at 44pt (rounded to logical pixels), centered within
  a minimum 48pt input target. Other platforms retain minimum 48dp targets.
  Shared SignInButtonMetrics applies to title and account-link/reauth controls.
- Account provider rows reserve enough vertical space for the physical targets.
- Title has fixed-English Terms of Service / Privacy Policy links with minimum
  48dp targets. Existing external-browser URLs work even after consent is recorded.
  These links do not imply agreement or change the existing consent workflow.
- Login languages remain fixed English as requested; optional data and marketing
  consent are not converted into sign-in requirements.

Existing reviewed functionality:
- External system-browser OAuth; no embedded WebView.
- In-app account deletion: Settings > account linking > Delete account. Request,
  cancellation and seven-day schedule remain unchanged. Server revokes stored Apple
  grants before purge and defers purge if revocation fails.
- Public account-deletion page supports requests without reinstalling the app;
  privacy/terms/deletion documents already disclose handling and retention.
- Read-only production /v1/auth/providers lists google and apple. This is capability
  evidence, not a completed live provider sign-in.

Validation evidence will be recorded below after final build/tests. Physical iOS/
Android devices, provider-console identity/consent configuration, App Store privacy
labels, Google Play Data safety/deletion URL entries and signed release submissions
still require their corresponding device/console evidence. Local tests do not
constitute Apple/Google approval.

Completed validation:
- Dedicated Debug executable cs-auth-review-20261221.exe builds successfully.
- Pure native metrics tests cover dp/logical .5, .586, 1 and 2, including fixed
  44pt iOS faces and >=48pt/dp inputs; title-cruise regression tests also pass.
- 48 real title captures at 640x850 and 640x1408 across all 12 language packs pass
  official aspect/English pixel comparisons, real Guest/policy input targets,
  both HTTPS policy command dispatches and unchanged currencies.
  output/title-brand-20261221/summary.json and per-run policy-links.tsv.
- Real Core browser/loopback service-double account linking, cancellation, late
  callback and dirty-wallet reauthentication pass at 850.
- Go Apple refresh-token exchange and revoke request tests pass (local issuer).
- Disposable MariaDB SQL account deletion/purge/token tests pass in
  output/store-review/services-1797818351579649900/sql-tests.log.

Public-doc finding (not a passing canonical-content audit): all 21 public URL
requests returned HTTP 200, but privacy.html and account-deletion.html differ from
current local server/web files on cdn.bigpixel.kr, bigpixel.kr and www.bigpixel.kr.
See output/store-review/public-links.json (passed=false). Latest document publication
is still required before release; no external site was modified in this task.

- Fresh social sign-in through real Core pointer/loopback at 1408 also passes,
  preserving another guest save and entering the authenticated account.
  output/social-signin/auth-guidelines-20261221-signin/1408/phases.log.
- Updated visual review: output/title-brand-20261221/index.html. It links the
  dedicated executable and all language/viewport screenshots.

- Final native + disposable SQL integration passes all four cases: deletion
  request/cancellation at 850 and 1408. Account settings and deletion explanation
  are opened using real Core pointer events, the real account endpoint is invoked,
  DB pending-deletion state is checked, and currencies are unchanged. Disposable
  container removed. output/store-review/services-1797818756173891900/summary.json.
- Targeted modified-file whitespace validation passes. Continuous campaign STOP
  remains present; no existing production account was reset or tested.

User follow-up: Android title/account sign-in lists Google above Apple; iOS lists Apple above Google. Guest remains last. Title entrance stagger follows the visible order; desktop title retains Apple-first order.

Order validation: compiled the actual title platform conditional and draw calls for Android, iOS and desktop in an isolated native harness; expected provider order and Guest-last assertions pass (output/title-brand-20261221/provider_order.cpp).

Final provider-order Debug rebuild passes; repeated 48-screen title regression across both heights and 12 languages passes. No continuous campaign resumed.

## Latest user correction: larger buttons and distinct Guest

The two provider font sizes differ within their official full-button source art;
no runtime label fitting is applied to Apple or Google. The new minimum face/target
height is 56 physical points/dp with uniform source scaling. At 1x, web width grows
216 -> 252 (+16.7%); iOS grows188 ->239 (about27%). Guest shares the same dimensions,
uses dark teal #286D79, white text and a lighter teal border; pressed fill #205963.
Apple/Google original images remain unchanged.

This supersedes the earlier 44pt iOS display constraint in this document. The HIG
44pt PNG instruction is specifically for Apple Design Resources standalone logo
files used to compose custom buttons. These resources are complete official
Apple button-generator results, with both logo and text baked in, scaled uniformly.
Apple and Google retain equal face dimensions on each platform; ordering and
English labels are unchanged. No account or continuous-campaign state changes.

Larger-button validation: Debug build and pure metrics tests pass. Repeated48 native screenshots (12 languages,850/1408) pass source aspect and fixed English checks, minimum56dp targets, policy links and unchanged wallet. Actual screenshot samples verify equal252x56 faces at1x and Guest teal pixels. Review HTML updated to the final captures.

Latest user choice: replace Guest teal with dark gray #414953, white text, border #78828E and pressed fill #303740. Keep current dimensions and provider ordering.

Final Guest gray build passes,48 native captures across12 languages and two heights pass; screenshots verify actual dark gray Guest pixels. Review HTML updated to final images.
