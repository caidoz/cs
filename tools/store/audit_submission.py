"""Evidence-based local submission gates. Never claims console/device approval."""
from pathlib import Path
import argparse,collections,datetime,hashlib,json,plistlib,re,struct,subprocess,sys,zipfile,xml.etree.ElementTree as ET
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('--aab',type=Path);p.add_argument('--apk',type=Path)
p.add_argument('--live-public-docs',action='store_true',help='Check all current public document bytes over HTTPS during this audit')
p.add_argument('--production-evidence',type=Path,help='Fresh read-only SSH verification of deployed service, binary and schema; never inferred from local SQL tests')
a=p.parse_args()
root=Path(__file__).resolve().parents[2];out=root/'output/store-review';out.mkdir(parents=True,exist_ok=True);rows=[]
def read(path):return (root/path).read_text(encoding='utf-8-sig')
def check(id,title,ok,evidence,stores='공통',scope='정적 검사'):
 rows.append(dict(id=id,title=title,status='PASS' if ok else 'FAIL',stores=stores,scope=scope,evidence=evidence))
def pending(id,title,evidence,stores='공통'):
 rows.append(dict(id=id,title=title,status='PENDING',stores=stores,scope='별도 실행·운영 확인 필요',evidence=evidence))
net=read('Classes/Config/NetConfig.h')
for n,key in enumerate(['NET_SKIP_TERMS','NET_SKIP_LOGIN','NET_FORCE_LOGIN_CHOICE_TEST'],1):check(f'SR-{n:03}',key+' 출시 우회 차단',bool(re.search(r'#define\s+'+key+r'\s+0\b',net)),'Classes/Config/NetConfig.h')
policy=read('Classes/Config/ReleasePolicy.h');check('SR-004','Release 디버그 메뉴·개발 모드 차단',all('#undef '+name in policy for name in ['DEVELOPMENT','GAMEDEBUG','DEBUGMENU']),'Classes/Config/ReleasePolicy.h; policy-tests.log')
check('SR-005','출시 보스 테스트 상시 개방 차단','constexpr bool TestAlwaysOpen = false;' in read('Classes/Data/BossRaidRules.h'),'Classes/Data/BossRaidRules.h; policy-tests.log')
android='{http://schemas.android.com/apk/res/android}';manifest=ET.fromstring(read('proj.android/app/AndroidManifest.xml'));app=manifest.find('application')
check('SR-006','평문 통신 차단',app.get(android+'usesCleartextTraffic')=='false','AndroidManifest.xml','구글·원스토어')
check('SR-007','계정 키 자동 백업 차단',app.get(android+'allowBackup')=='false' and app.get(android+'fullBackupContent')=='false','AndroidManifest.xml','구글·원스토어')
rules=ET.fromstring(read('proj.android/app/res/xml/data_extraction_rules.xml'))
check('SR-008','클라우드·기기 이전의 계정 파일 제외',all({e.get('domain') for e in rules.find(kind)}=={'root','file','database','sharedpref','external'} for kind in ['cloud-backup','device-transfer']),'data_extraction_rules.xml','구글·원스토어')
permissions={n.get(android+'name') for n in manifest.findall('uses-permission')}
check('SR-009','불필요한 민감 권한 없음',not any(name in permissions for name in ['android.permission.READ_CONTACTS','android.permission.RECORD_AUDIO','android.permission.ACCESS_FINE_LOCATION','android.permission.MANAGE_EXTERNAL_STORAGE']),'소스 매니페스트 검사; 최종 병합 별도','구글·원스토어')
check('SR-010','알림 재예약 수신기 비공개',all(r.get(android+'exported')=='false' for r in app.findall('receiver')),'AndroidManifest.xml','구글·원스토어')
gradle=read('proj.android/app/build.gradle');props=read('proj.android/gradle.properties')
targetSdk=re.search(r'PROP_TARGET_SDK_VERSION\s*=\s*(\d+)\b',props)
check('SR-011','API 36 이상·게임 카테고리로 세로 게임 정책 적용',bool(targetSdk) and int(targetSdk.group(1))>=36 and app.get(android+'appCategory')=='game','gradle.properties; AndroidManifest.xml','구글')
check('SR-012','결제 SDK 8·서버 검증 준비 전 신규 결제 차단',"billing:8." in gradle and 'IapVerificationReady()' in read('Classes/Func_Iap.cpp'),'app/build.gradle; store_capability_test.go','구글')
check('SR-013','원스토어에 Play 결제 빌드 오제출 차단',"distributionStore != 'google'" in gradle,'app/build.gradle','원스토어')
check('SR-014','Release lint 검사를 생략하지 않음','checkReleaseBuilds true' in gradle and 'abortOnError true' in gradle,'app/build.gradle','구글')
java=read('proj.android/app/src/org/cocos2dx/cpp/AppActivity.java')
check('SR-015','광고 요청 전 UMP 확인','consent.canRequestAds()' in java and 'loadAndShowConsentFormIfRequired' in java,'AppActivity.java','구글·원스토어')
check('SR-016','광고 개인정보 선택 재진입','showPrivacyOptionsForm' in java and 'getPrivacyOptionsRequirementStatus' in java and 'DeviceSettings::AdPrivacyCommand' in read('Classes/MenuRenewalOptions.inc'),'AppActivity.java; MenuRenewalOptions.inc','구글·원스토어')
check('SR-017','동의 변경 전 진행 중 광고·캐시 무효화','++a.loadGeneration;a.cachedRewarded=null' in java,'AppActivity.java','구글·원스토어')
check('SR-018','광고 완료 콜백만 보상','ad.show(this, reward -> rewardEvent(token, 1))' in java,'AppActivity.java; rewarded SDK 실기기 검증 별도','구글')
check('SR-019','광고 미설정·미지원 제공 숨김','if(!adsAvailable())' in read('Classes/ProgressionRuntime.inc'),'ProgressionRuntime.inc')
profile=plistlib.loads((root/'proj.ios_mac/ios/Info.plist').read_bytes())
check('SR-020','Apple 식별자·기본 언어·실행 화면',profile['CFBundleIdentifier']=='kr.bigpixel.cs' and profile['CFBundleDevelopmentRegion']=='ko' and bool(profile.get('UILaunchStoryboardName')),'ios/Info.plist','애플')
check('SR-021','Apple ATS 포괄 예외 없음',not profile.get('NSAppTransportSecurity',{}).get('NSAllowsArbitraryLoads',False),'ios/Info.plist','애플')
privacy=plistlib.loads((root/'proj.ios_mac/ios/PrivacyInfo.xcprivacy').read_bytes())
check('SR-022','Apple 필수 이유 API 선언',len(privacy['NSPrivacyAccessedAPITypes'])==3 and privacy['NSPrivacyTracking'] is False,'PrivacyInfo.xcprivacy; 실제 Archive 리포트 별도','애플')
staged=root/'output/store-review/ios-package-review.app/PrivacyInfo.xcprivacy'
check('SR-023','Apple 패키지에 개인정보 매니페스트 포함',staged.exists() and staged.read_bytes()==(root/'proj.ios_mac/ios/PrivacyInfo.xcprivacy').read_bytes(),'ios-stage.log; Xcode 실행 결과가 아닌 패키징 검사','애플')
tls=read('cocos2d/cocos/network/HttpAsynConnection-apple.m')
check('SR-024','Apple 인증서·호스트 검증 및 오류 허용 제거','SecPolicyCreateSSL(true' in tls and 'SecTrustEvaluateWithError' in tls and 'SecTrustSetExceptions' not in tls,'HttpAsynConnection-apple.m; Mac 런타임 검증 별도','애플')
check('SR-025','게임 내 계정 삭제·취소 UI 연결','accountRequest(1)' in read('Classes/SocialAuthUi.inc') and 'accountRequest(2)' in read('Classes/SocialAuthUi.inc'),'SocialAuthUi.inc; 실제 SQL/native 결과 별도')
check('SR-026','삭제 예약 재시도로 유예 기간 연장 금지','COALESCE(delete_at, ?)' in read('server/go/consent.go'),'consent.go; TestStoreReviewAccountDeletion')
check('SR-027','만료 삭제 작업을 서버가 수행','time.NewTicker(15 * time.Minute)' in read('server/go/main.go') and 'st.PurgeDeleted(job)' in read('server/go/main.go'),'main.go; 실제 운영 실행 상태 별도')
check('SR-028','삭제·차단 계정의 기존 JWT 거절','account no longer exists' in read('server/go/main.go') and 'account restricted' in read('server/go/main.go'),'main.go; TestStoreReviewDeletedAccountToken')
check('SR-029','앱 재설치 없이 웹 삭제 요청 수단','mailto:support@bigpixel.kr?subject=Castle%20Survivor%20Account%20Deletion' in read('server/web/account-deletion.html'),'server/web/account-deletion.html; 공개 배포 별도','구글')
check('SR-030','보상형 광고·결제의 개인정보 문서 반영','Google Mobile Ads' in read('server/web/privacy.html') and '구매 토큰' in read('server/web/privacy.html'),'server/web/privacy.html; 운영·법적 최종 확인 별도')
check('SR-031','공개 닉네임 금칙어 검사','baseline filter' in read('server/go/nickname.go'),'nickname.go; 필터는 운영 심의를 대체하지 않음')
check('SR-032','닉네임 신고·차단·해제 경로','"report"' in read('Classes/AsyncSiegeProtocol.inc') and '"unblock"' in read('Classes/AsyncSiegeUi.inc'),'AsyncSiegeUi.inc; TestStoreReviewPlayerSafety')
check('SR-033','신고·차단은 서버 전용 데이터','"player_report":' in read('server/go/dump.go') and '"player_block":' in read('server/go/dump.go'),'migration 017; dump.go')
odds=json.loads(read('content/store-odds.json'))
check('SR-034','공개 확률표의 실제 추첨 소스 일치',all(hashlib.sha256((root/f).read_bytes()).hexdigest()==digest for f,digest in odds['source_sha256'].items()),'content/store-odds.json; native odds export')
check('SR-035','4 히어로 조합·6 상자 개별 확률 합계',all(abs(sum(v['percent'] for v in tier['items'])-100)<1e-7 and sum(v['tickets'] for v in tier['items'])==tier['total_tickets'] for profile in odds['profiles'] for tier in profile['tiers']),'content/store-odds.json')
check('SR-036','히어로 해금 시 추첨 캐시 갱신','heroMasks[tier]==heroMask' in read('Classes/Func_Gacha.cpp'),'Func_Gacha.cpp; 같은 레벨의 4 조합 native 검사')
check('SR-037','판매 전 게임 안 개별 확률표 접근','TOUCH_FUNC_SHOP_GACHA_RATES' in read('Classes/Func_Menu.cpp'),'Func_Menu.cpp; UI native 별도')
check('SR-038','원본 저작권 명칭을 공식 모바일판으로 사칭하지 않음',not any(v in read('server/web/index.html') for v in ['GTA','Rockstar','Grand Theft']),'공개 홈페이지 문구 정적 검사; 전체 아트 권리 증빙 별도')
icon=root/'proj.ios_mac/ios/Images.xcassets/AppIcon.appiconset/AppIcon-1024.png'
with Image.open(icon) as im:opaque=im.size==(1024,1024) and im.convert('RGBA').getchannel('A').getextrema()==(255,255)
check('SR-039','Apple 1024 아이콘 크기·불투명',opaque,str(icon.relative_to(root)),'애플')
if a.aab:
 with zipfile.ZipFile(a.aab) as archive:
  libs=[n for n in archive.namelist() if n.startswith('base/lib/') and n.endswith('.so')];aligned=bool(libs);details=[]
  for name in libs:
   data=archive.read(name);assert data[:4]==b'\x7fELF' and data[4]==2
   offset=struct.unpack_from('<Q',data,32)[0];size,count=struct.unpack_from('<HH',data,54)
   aligns=[]
   for i in range(count):
    typ,flags,off,addr,phys,fs,ms,align=struct.unpack_from('<IIQQQQQQ',data,offset+i*size)
    if typ==1:aligns.append(align);aligned&=align>=16384 and off%16384==addr%16384
   details.append(dict(file=name,load_alignment=aligns))
  (out/'elf-alignment.json').write_text(json.dumps(details,indent=2),encoding='utf-8')
  apkAligned=True
  if a.apk:
   with zipfile.ZipFile(a.apk) as apk, a.apk.open('rb') as raw:
    for item in apk.infolist():
     if not item.filename.startswith('lib/') or not item.filename.endswith('.so'):continue
     if item.compress_type==zipfile.ZIP_STORED:
      raw.seek(item.header_offset);header=raw.read(30);nameSize,extraSize=struct.unpack_from('<HH',header,26)
      apkAligned&=(item.header_offset+30+nameSize+extraSize)%16384==0
  check('SR-040','AAB ELF 및 APK 내 네이티브 16KB 정렬',aligned and apkAligned,str(a.aab)+'; '+str(a.apk),'구글·원스토어','실제 산출물')
  check('SR-041','배포 AAB 64비트 전용 및 서명 포함',all('/arm64-v8a/' in n for n in libs) and any(n.startswith('META-INF/') and n.endswith(('.RSA','.EC','.DSA')) for n in archive.namelist()),str(a.aab),'구글','실제 산출물')
else:
 pending('SR-040','Release AAB ELF 16KB 정렬','Release 산출물 필요','구글·원스토어');pending('SR-041','Release AAB 64비트·서명','Release 산출물 필요','구글')
merged=root/'proj.android/app/build/intermediates/merged_manifests/release/processReleaseManifest/AndroidManifest.xml'
if merged.exists():
 final=ET.parse(merged).getroot();finalapp=final.find('application')
 check('SR-042','최종 Release 게임 분류·비디버그·백업 차단',finalapp.get(android+'debuggable','false')=='false' and finalapp.get(android+'allowBackup')=='false' and finalapp.get(android+'appCategory')=='game',str(merged.relative_to(root)),'구글','실제 병합 매니페스트')
else:pending('SR-042','최종 Release 매니페스트','Release 빌드 필요','구글')
external=[
 ('SR-043','공개 약관·개인정보·확률표·삭제 페이지의 최신 배포','public-links.json; 저장소 수정만으로 공개 사이트가 바뀌지 않음','공통'),
 ('SR-044','스토어별 실제 상품·가격·종류·상태와 등록표 일치','각 콘솔·테스트 계정 필요. Apple 패스 유형은 별도 설정','공통'),
 ('SR-045','실기기 결제 성공·취소·지연·재시작·복구·환불','단위 테스트의 성공 검증기는 실제 스토어 결제가 아님','공통'),
 ('SR-046','Apple StoreKit 결제·구매 복원·서버 영수증 검증','현재 iOS 어댑터 없음. 출시 차단','애플'),
 ('SR-047','원스토어 SDK V21·서버 검증·복구·PNS','현재 Play 어댑터만 있음. 출시 차단','원스토어'),
 ('SR-048','Apple 네이티브 로그인과 동등 로그인 선택','현 브라우저 인증을 iOS 네이티브 인증으로 인증한 적 없음','애플'),
 ('SR-049','Apple 로그인 토큰 취소·서버 알림','현재 refresh-token 취소 및 Apple 서비스 ID 알림 검증 미완료','애플'),
 ('SR-050','현행 Xcode 26 이상·iOS 26 SDK Archive·서명·검증','2026-12-08 공식 안내 재확인. Windows에서 실제 Archive 실행 불가; 최소 OS 설정만으로 SDK 인증하지 않음','애플'),
 ('SR-051','Apple Archive 개인정보 보고서·SDK 매니페스트','정적 plist 통과는 Archive 검증 완료가 아님','애플'),
 ('SR-052','API36·16KB OS·노치·백그라운드 실기기 실행','빌드와 Windows 뷰포트는 실기기 인증이 아님','구글·원스토어'),
 ('SR-053','광고 지역 동의·거부·철회·재시도·완료·취소','실제 AdMob 앱/메시지/단위 설정 및 테스트 기기 필요','구글·원스토어'),
 ('SR-054','개인정보 라벨·Data safety·광고 포함 선언','서버 수집·보관·SDK 실제 설정과 각 콘솔 응답 일치 필요','공통'),
 ('SR-055','판매 국가·연령 등급·확률형 아이템·폭력성 응답','14세 미만 계정은 현재 차단; 등급 설문·국내 등급분류 별도','공통'),
 ('SR-056','심사용 접속 계정·무료 진입·유료 기능 설명','검수용 실제 계정과 검수 메모를 콘솔에 제공; 허위 계정 금지','공통'),
 ('SR-057','개인정보 보관·백업·로그 만료와 문의 운영','문서의 14일/7일/3개월 등 실제 운영 설정 확인 필요','공통'),
 ('SR-058','UGC 신고 대응·운영 금칙어 유지·처리 기록','서버 player_report 공개 신고 큐의 담당 운영자와 처리 절차 필요','공통'),
 ('SR-059','이미지·음악·폰트·코드 라이선스 및 홍보 스샷','전체 자산의 권리 증빙과 실제 플레이를 반영한 등록 이미지 필요','공통'),
 ('SR-060','지원 URL·고객센터 회신·사업자 정보','공개 문서·스토어 설명의 연락처를 실제 운영 가능 여부로 확인','공통'),
 ('SR-061','오프라인·서버 장애·점검·계정 충돌 실기기 QA','기존 QA 기록과 최신 Release 앱에서 재확인','공통'),
 ('SR-062','Apple IPv6 DNS64/NAT64·TLS 실행','소스 수정은 완료했지만 Mac/iPhone의 거부 인증서·호스트·IPv6 검증 필요','애플'),
 ('SR-063','Release 패키지 설치와 핵심 게임 1회 완주','서명된 산출물 설치부터 첫 보상·패스·대전·삭제까지 기기 검사','공통'),
 ('SR-064','운영 서버 신규 코드·017 마이그레이션 적용','격리 DB 테스트 통과만으로 운영 적용 완료로 표시하지 않음','공통')]
for item in external:
 if item[0]=='SR-043' and a.live_public_docs:
  run=subprocess.run([sys.executable,str(root/'tools/store/check_public_links.py')],capture_output=True,text=True,encoding='utf-8')
  check(item[0],item[1],run.returncode==0,'Live HTTPS comparison: output/store-review/public-links.json; '+run.stdout.strip(),item[3],'실제 공개 문서 21개 응답·현재 원본 비교')
 elif item[0]=='SR-064' and a.production_evidence:
  try:
   evidence=json.loads(a.production_evidence.read_text(encoding='utf-8-sig'))
   deployed=json.loads(read('reports/production-social-deployment.json'))
   release=json.loads(read('output/social-current-release/manifest.json'))
   age=(datetime.datetime.now(datetime.timezone.utc)-datetime.datetime.fromisoformat(evidence['verified_utc'])).total_seconds()
   ok=(0<=age<=86400 and evidence['server_active']=='active' and
       evidence['server_schema']==release['schema_version']==deployed['schema_after'] and
       evidence['server_binary_sha256']==release['binary_sha256']==deployed['binary_sha256'] and
       deployed['production_deployed'] is True and release['deployed'] is True)
  except (OSError,ValueError,KeyError,TypeError):ok=False
  check(item[0],item[1],ok,str(a.production_evidence)+'; reports/production-social-deployment.json; output/social-current-release/manifest.json',item[3],'운영 SSH 읽기 검증 및 실제 배포 기록; 24시간 이내 증거')
 else:pending(*item)
versionRun=subprocess.run([sys.executable,str(root/'tools/store/verify_display_version.py')],capture_output=True,text=True,encoding='utf-8')
versionOk=versionRun.returncode==0
versionEvidence='tools/store/verify_display_version.py; '+versionRun.stdout.strip()
if a.aab and versionOk:
 expected=('ver '+json.loads(versionRun.stdout)['android']+'\0').encode('utf-8')
 with zipfile.ZipFile(a.aab) as archive:
  games=[n for n in archive.namelist() if n.startswith('base/lib/') and n.endswith('/libMyGame.so')]
  versionOk=bool(games) and all(expected in archive.read(name) for name in games)
 versionEvidence+='; AAB native display literal present='+str(versionOk)
check('SR-065','게임 표시 버전과 Android/iOS 빌드 메타데이터 일치',versionOk,versionEvidence,'Apple·Google','소스 및 지정 AAB 검사; iOS Archive 인증 아님')
catalogRun=subprocess.run([sys.executable,str(root/'tools/store/verify_release_catalog.py')],capture_output=True,text=True,encoding='utf-8')
check('SR-066','출시 로비의 미구현 행사·제안 상품 노출 차단',catalogRun.returncode==0,'tools/store/verify_release_catalog.py; '+catalogRun.stdout.strip(),'공통','컴파일 모델·Release 소스 연결 확인; 실기기 Release 인증 아님')
deploymentTargets=re.findall(r'IPHONEOS_DEPLOYMENT_TARGET\s*=\s*(\d+(?:\.\d+)?)\s*;',read('proj.ios_mac/cs.xcodeproj/project.pbxproj'))
check('SR-067','iOS 앱 프로젝트 최소 OS 13 이상',bool(deploymentTargets) and all(int(v.split('.')[0])>=13 for v in deploymentTargets),'project.pbxproj; configured targets='+','.join(deploymentTargets),'애플','앱 프로젝트 정적 설정; 실제 Archive·SDK·실기기 인증 아님')
if merged.exists():
 finalSdk=final.find('uses-sdk')
 effectiveTarget=finalSdk.get(android+'targetSdkVersion','0') if finalSdk is not None else '0'
 check('SR-068','Release 병합 매니페스트의 실제 대상 API 36 이상',effectiveTarget.isdigit() and int(effectiveTarget)>=36,str(merged.relative_to(root))+'; targetSdkVersion='+effectiveTarget,'구글','실제 Release 병합 결과; 실기기 인증 아님')
else:pending('SR-068','Release 병합 대상 API','Release 빌드 필요','구글')
webviewRun=subprocess.run([sys.executable,str(root/'tools/ios/webview_audit.py')],capture_output=True,text=True,encoding='utf8')
check('SR-069','iOS 금지 웹뷰 API 제거 및 실제 앱 타깃 WebKit 연결',webviewRun.returncode==0,'tools/ios/webview_audit.py; '+webviewRun.stdout.strip(),'애플','소스·빌드 그래프 검사; 실제 Apple SDK 및 실행 인증 아님')
pending('SR-070','iOS 실제 바이너리의 옛 웹뷰 심볼·WKWebView 실행','Mac에서 webview_audit.py --bundle 실제cs.app(내장 프레임워크 포함); HTTPS·로컬 HTML·JS 콜백·뒤로/닫기·화면 복귀를 실기기/시뮬레이터에서 확인','애플')
launchRun=subprocess.run([sys.executable,str(root/'tools/store/check_launch_drawables.py')],capture_output=True,text=True,encoding='utf8')
check('SR-071','Android 구버전 시작 배경의 실제 래스터 리소스','errors' in launchRun.stdout and launchRun.returncode==0,'tools/store/check_launch_drawables.py; '+launchRun.stdout.strip(),'구글·원스토어','정적 사전 검사와 별도로 에뮬레이터/기기 시작 검증 필요')
title_flow=read('Classes/TitleLoginFlow.inc')
reset_body=title_flow.split('void TitleLoginReset(){',1)[1].split('void TitleLoginStart(',1)[0]
check('SR-072','Release 개발용 초기화 단추·실행 차단',
      '#if defined(GAMEDEBUG) && !CS_STORE_RELEASE' in reset_body and
      '#if defined(GAMEDEBUG) && !CS_STORE_RELEASE && !defined(CS_STEAM_PC)' in title_flow,
      'TitleLoginFlow.inc; release-title-guard-proof.json; actual API36 ARM64 Release UI')
counts=dict(collections.Counter(v['status'] for v in rows));report=dict(date='2026-12-10',started='2026-12-07',store_submission_ready=False,counts=counts,checks=rows)
(out/'submission-audit.json').write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
doc=['# 세 스토어 심사 QA — 2026-12-07 시작, 12-10 검증','',f"자동 확인 {counts.get('PASS',0)}개 통과 / {counts.get('FAIL',0)}개 실패 / 외부 확인 {counts.get('PENDING',0)}개 미완료. **제출 승인 상태가 아니다.**",'', '| ID | 대상 | 항목 | 상태 | 근거·검증 범위 |','|---|---|---|---|---|']
for row in rows:doc.append('| '+' | '.join(str(row[k]).replace('|','/') for k in ['id','stores','title','status','evidence'])+' |')
doc+=['','## 사용 서비스와 공식 기준','', '- Apple: [심사 지침](https://developer.apple.com/app-store/review/guidelines/), [계정 삭제](https://developer.apple.com/help/app-review/guideline-reference/5-1-1-account-deletion), [필수 이유 API](https://developer.apple.com/documentation/bundleresources/describing-use-of-required-reason-api), [SDK 제출 요구](https://developer.apple.com/support/upcoming-requirements/).','- Google Play: [사용자 데이터](https://support.google.com/googleplay/android-developer/answer/10144311), [계정 삭제](https://support.google.com/googleplay/android-developer/answer/13327111), [API 대상](https://support.google.com/googleplay/android-developer/answer/11926878), [16KB](https://developer.android.com/guide/practices/page-sizes).','- 광고: [AdMob UMP 동의와 개인정보 선택](https://developers.google.com/admob/android/privacy).','- 원스토어: [검증 기준](https://onestore-dev.gitbook.io/dev/docs/review/one-store-review-guideline), [검증 요청](https://onestore-dev.gitbook.io/dev/docs/apps/request-for-review), [결제 SDK V21](https://onestore-dev.gitbook.io/dev/tools/billing/v21).','', '서비스 범위: 게스트·Google·Apple 계정, 저장·삭제, 결제·복원, AdMob·UMP, 알림, 확률형 상자, 닉네임·비동기 대전, CDN·공개 문서. 실시간 채팅·구독 자동 갱신·현금 환전·위치/연락처/카메라/마이크 서비스는 현재 구현에 없으며 해당 기능을 추가하면 재검토한다.','', '금칙어 필터는 초기 방어이며 모든 언어의 유해 표현을 판정하는 인증이 아니다. 신고 확인은 player_report의 open 큐에서 원문·대상·처리 상태를 확인하고 필요 시 nickname·account 차단 정책으로 처리한다. 게임 화면과 개인정보 안내도 변경 시 함께 갱신한다.','']
doc+=['','## 2026-12-08 제출 최소 버전 재확인','',
 'Google Play 신규 앱·업데이트는 대상 API 36 이상이 현재 최소 요건이다. 소스 설정뿐 아니라 Release 병합 결과도 SR-068에서 확인한다. [공식 API 안내](https://support.google.com/googleplay/android-developer/answer/11926878?hl=en-en).',
 'Apple의 현행 업로드 최소 요건은 Xcode 26 이상과 iOS 26 SDK 이상이며, iOS 앱의 최소 지원 OS는 13 이상이다. 현재 앱 프로젝트는 15.0으로 설정돼 있지만 실제 SDK·서명·Archive 검증은 SR-050에 보류한다. [SDK 요건](https://developer.apple.com/support/upcoming-requirements/?id=02032026a), [최소 지원 OS](https://developer.apple.com/support/upcoming-requirements/requirement-20260909a/).',
 '2027년 4월부터는 iOS 27 SDK 이상·최소 지원 iOS 15 이상 요건이 예정돼 있다. 그 이후 제출할 때 다시 대조한다. [Apple 제출 안내](https://developer.apple.com/app-store/submitting/).','']
(root/'docs/store/review_checklist_20261207.md').write_text('\n'.join(doc),encoding='utf-8')
print(json.dumps(dict(counts=counts,store_submission_ready=False),ensure_ascii=True))
if counts.get('FAIL'):raise SystemExit(1)
