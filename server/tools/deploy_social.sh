#!/usr/bin/env bash
# 소셜 로그인과 친구/성단 서버 반영 절차. 운영 서버(ubuntu)에서 실행한다.
#
#   사용: 이 파일과 server/ 폴더를 서버에 올린 뒤
#         bash tools/deploy_social.sh              # 점검만(아무것도 바꾸지 않음)
#         bash tools/deploy_social.sh --apply      # 백업 -> 마이그레이션 -> 빌드 -> 교체
#
#   하지 않는 것: nginx 편집, 구글 시크릿 기록. 둘 다 마지막에 안내만 한다.
set -euo pipefail

APPLY=0; [ "${1:-}" = "--apply" ] && APPLY=1
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
DB=insam
STAMP="$(date +%Y%m%d-%H%M)"
export PATH="$PATH:/usr/local/go/bin" GOTOOLCHAIN=local

say() { printf '\n== %s ==\n' "$*"; }

say "현재 상태"
CUR="$(sudo mysql "$DB" -N -e 'select max(version) from schema_version')"
LATEST=0
for f in "$ROOT"/migrations/*.sql; do
  n=$((10#$(basename "$f" | cut -c1-3)))
  [ "$n" -le "$LATEST" ] || LATEST="$n"
done
echo "schema_version = $CUR  (이 저장소 최신 = $LATEST)"
systemctl is-active insamd || true
sudo sed 's/=.*/=<숨김>/' /etc/insam/insamd.env
echo "nginx 에서 /oauth/ 경로:"
sudo grep -n "oauth" /etc/nginx/sites-available/insam || echo "  (없음 - 아래 안내대로 추가해야 한다)"

PENDING=""
for f in "$ROOT"/migrations/*.sql; do
  n=$((10#$(basename "$f" | cut -c1-3)))
  [ "$n" -gt "$CUR" ] && PENDING="$PENDING $f"
done
say "적용할 마이그레이션"
echo "${PENDING:-없음}"

if [ "$APPLY" -ne 1 ]; then
  echo; echo "점검만 했다. 실제로 반영하려면 --apply"; exit 0
fi

say "1) 백업"
sudo /opt/insam/backup.sh
sudo cp /opt/insam/insamd "/opt/insam/insamd.prev-$STAMP"

say "2) 마이그레이션(버전 순서대로, 이미 적용된 것은 건너뜀)"
for f in $PENDING; do echo "-> $f"; sudo mysql "$DB" < "$f"; done

say "3) 빌드와 시험"
( cd "$ROOT/go" && go build -o /tmp/insamd.new . && go test ./... )

say "4) 교체"
sudo install -m 755 /tmp/insamd.new /opt/insam/insamd
sudo systemctl restart insamd
sleep 2
curl -fsS http://127.0.0.1:8080/healthz && echo
curl -s -o /dev/null -w "auth/providers -> %{http_code}\n" http://127.0.0.1:8080/v1/auth/providers
SOCIAL_STATUS="$(curl -sS -o /dev/null -w '%{http_code}' -H 'Content-Type: application/json' --data '{"action":"status"}' http://127.0.0.1:8080/v1/social)"
echo "social (unauthenticated) -> $SOCIAL_STATUS (expected 401)"
if [ "$SOCIAL_STATUS" != 401 ]; then
  echo "소셜 API 확인 실패: 404는 이전 바이너리/라우팅, 200은 인증 검사를 확인해야 합니다." >&2
  exit 1
fi

cat <<'EOF'

== 남은 일(사람이 한다) ==
A. /etc/insam/insamd.env 에 세 줄을 추가한다(값은 구글 콘솔에서 받은 것):
     INSAM_PUBLIC_URL=https://api.bigpixel.kr
     INSAM_GOOGLE_CLIENT_ID=...
     INSAM_GOOGLE_CLIENT_SECRET=...
   그 뒤 sudo systemctl restart insamd
B. /etc/nginx/sites-available/insam 의 server 블록에 /v1/ 과 같은 방식으로 추가:
     location /oauth/ { proxy_pass http://127.0.0.1:8080; }
   sudo nginx -t && sudo systemctl reload nginx
C. 확인: curl https://api.bigpixel.kr/v1/auth/providers  -> google 이 보여야 한다.
D. /v1/social 에 인증 없이 {"action":"status"}를 POST하면 401이어야 한다.
   외부 주소만 404라면 /v1/ 프록시와 실제 서비스 바이너리를 확인한다.
되돌리기: sudo install -m 755 /opt/insam/insamd.prev-<시각> /opt/insam/insamd && sudo systemctl restart insamd
         (DB는 별도 백업에서 판단한다. 적용한 마이그레이션을 자동으로 되돌리지 않는다.)
EOF
