# Release switches: shooter, PVP and social friends

`server/features.json` starts with all three features **false**. Implementations,
mode IDs, saves, earned rewards and existing receipts are retained. Opening and
closing require no new client build after this version is installed.

The selected transport is the existing server `/v1/status` response. There is no
second CDN configuration source with competing precedence. The server reads the
JSON file for each status/action request, sends it under `features`, and marks
status responses `Cache-Control: no-store`. Clients refresh status every30 seconds;
an opening expires after90 seconds without a valid response. Missing or malformed
configuration closes all three features; a new process starts closed.

## Initial server setup

Deploy the reviewed server/client changes through the normal release procedure.
Install the supplied JSON to an administrator-controlled readable path, e.g.
`/etc/insam/features.json`, and set this in the server environment:

```text
INSAM_FEATURES_FILE=/etc/insam/features.json
```

If the variable is absent, the server reads `features.json` relative to its working
directory. Missing files close the features. No database migration is required.
The file path is not an unauthenticated writable HTTP endpoint.

## Later opening / closing

Modify the file atomically. The repository supplies an operator helper; these
examples edit a local file, and do not upload anything:

```powershell
python tools/features/set_features.py --pvp on --dry-run
python tools/features/set_features.py --pvp on
python tools/features/set_features.py --shooter on --social on
python tools/features/set_features.py --pvp off --shooter off --social off
```

When running the helper on the server, pass `--file /etc/insam/features.json`.
The server immediately uses the replaced file; clients apply it on their next
status refresh. Never partially overwrite the live JSON while a process reads it.

## Merchandise dependency

`product_features` maps exact store product IDs to required feature names:

```json
{
  "schema": 1,
  "pvp": false,
  "castle_shooter": false,
  "social_friends": false,
  "product_features": {
    "example_pvp_only_sku": ["pvp"]
  }
}
```

The example SKU is not a new product. If a real mode-specific product is added,
declare its dependency here. Its shop/liveops offer and direct purchase initiation
use the same policy, and return when all required features open. Learned product
dependencies remain during the client session even if a subsequent response omits
them, so an invalid/default response cannot accidentally expose a related offer.

The current store audit found no shooter-, PVP- or friend-exclusive live SKU.
The adventure, companion collection and boss-raid passes are independent of PVP;
general currencies, equipment and board-expansion products remain independent.
Accordingly the shipped mapping is empty. Existing owned-pass reward inspection,
restore purchases and validated pending receipt fulfillment are never disabled by
a release switch. This prevents closing a mode from stranding a paid transaction.

## Entry and recovery behavior

- Shooter: hide its challenge row and reject tier/start/resume input while closed.
  If it closes during play, checkpoint and close the view without deleting its run.
  Equipment and companion challenge modes stay available.
- PVP: hide the shortcut and protection header entry, reject practice and new
  matchmaking, and disable surprise encounters. Normal expedition/PVE continues
  through its existing path. Both client and server block new starts/publications.
- Previously committed PVP encounter nonces and open battles may be recovered
  without rerolling or charging again. Result/damage settlement and moderation
  remain available. New/no-record branches reject closure before creating fees
  or opponents. Client lost-response journals are preserved and reconciled.
- Social friends: hide and reject the social hub/legacy friends entries, suppress
  new polls/mutations, and reject the server endpoint while closed. Already sent
  claim replies/account reloads finish. Account sign-in/linking, mailbox and
  account deletion are independent and remain available.

## Checks

- `tools/features/test_features.cmd`: actual C++ JSON parser, closed defaults,
  independent switches,90-second expiry, malformed replies, related offers and
  reopen without restarting.
- `go test ./...` in `server/go`: full server unit suite, hot replacement,
  schema validation, merchandise rules and closed endpoint protection.
- `python tools/features/verify_native_features.py`: isolated native off/on/off
  cycle, entry hit targets, blocked direct calls/purchases, actual liveops offers,
  unaffected challenges and unchanged wallet/inventory/journals; three captures.

Evidence is written under `output/feature-release-20261221/`. No production
deployment or modification of the live server configuration is performed by these
test commands.

## Verification result (2026-12-21)

Both native Debug and fixed-clock F2P QA builds passed. C++ switch tests,
full Go suite and warehouse supply model tests passed. Native off/on/off run
`output/feature-release-20261221/native-1797784613860123600/summary.json`
passed all three phases, including direct entry and SKU purchase rejection.

The same natural F2P account resumed at day68/visit1, retaining its exact prior
serverdb.dat bytes. Account/state backups and SHA256 continuity proof are under
`output/feature-release-20261221/campaign-resume-1797784939158958300/`.
The previously stalled wave completed through actual reward confirmation in
phase06450; the runner continues toward its existing100-day target. This is
continued testing, not evidence that the whole campaign is complete. No currency,
energy, inventory, receipt or reward was injected.
