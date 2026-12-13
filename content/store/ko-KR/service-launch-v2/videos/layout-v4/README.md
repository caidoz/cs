# 홍보 영상 가변 구도

`layout-samples.png`는 6개 대표 컷, 번호 PNG는 9개 컷의 중간 프레임이다. 최종 영상은 `../google/gameplay-1920x1080-dynamic-v4.mp4`다. 게임 촬영본은 기존 네이티브 격리 촬영이며 iOS 제출용 촬영이 아니다.

`battlefield-plate.png`는 built-in image_gen으로 생성했다. 승인 구도의 시안을 참고해 만든 홍보 배경으로 실제 게임 영상은 들어 있지 않다. 실제 게임 부분은 별도 합성하며 장면별로 잘라 확대하거나 좌우에 배치한다. 글자는 생성 이미지에 넣지 않고 기존 OFL Pretendard Bold로 별도 렌더링한다.

생성 프롬프트:

Create a clean background plate for the approved Castle Survivor 16:9 promotional video composition shown. Preserve the gorgeous dense detailed pixel-art castle on left with huge ornate short cannon and little heroes, enemy army on right facing LEFT, moonlit navy battlefield, giant moon right top, railway across full bottom, sparks, excellent rich polished game advertisement pixel aesthetic. REMOVE ALL typography, logos, gold borders, central phone screen and central gameplay screenshot. In their place extend continuous quiet dark moonlit battlefield sky across middle 40 percent, with distant fortress silhouettes; middle ground railway matching side railway at bottom. No central castle duplicate. Keep left castle and right army massive with foreground depth, avoid empty flat backgrounds, keep upper left and upper right darker sky areas for separate later headlines. No lettering anywhere. Full bleed 16:9 wide background plate. This will sit behind actual unmodified gameplay footage inserted in changing layouts.
