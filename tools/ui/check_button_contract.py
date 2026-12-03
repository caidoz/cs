"""Reject parallel button renderers and keep the shared layout contract executable."""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[2]
errors = []
inventory = []
for path in sorted((ROOT / 'Classes').rglob('*')):
    if path.suffix not in ('.cpp', '.h', '.inc'):
        continue
    text = path.read_text(encoding='utf-8-sig')
    clean = re.sub(r'/\*.*?\*/|//[^\n]*', '', text, flags=re.S)
    relative = path.relative_to(ROOT).as_posix()
    for pattern in (r'\bDrawUiRaisedButton\s*\(', r'\bDrawUiGoldFrame\s*\(',
                    r'\bmergeButtonFrame\s*\(', r'\bclassicLobbyNavFrame\s*\(',
                    r'\bDrawWin3\s*\(\s*WP_(?:BLUE|YELLOW)_X',
                    r'\bstyle\.frame\s*='):
        if re.search(pattern, clean):
            errors.append(f'{relative}: forbidden separate button path {pattern}')
    if path.name != 'UiButtonControls.inc' and re.search(r'\b(?:UiControls::raised|RaisedButton::palette)\s*\(', clean):
        errors.append(f'{relative}: button frame implementation outside shared renderer')
    if path.name != 'UiButtonControls.inc':
        for declaration in re.finditer(r'UiAction::Button\s+(\w+)\s*;', clean):
            var = declaration.group(1)
            chunk = clean[declaration.end():].split('DrawUiActionButton(', 1)[0]
            if re.search(rf'\b{var}\.surface\s*=\s*UiAction::(?:Shortcut|LobbyNavigation)', chunk):
                continue
            if re.search(rf'\b{var}\.(?:iconSize|textZoom|titleZoom)\s*=', chunk):
                errors.append(f'{relative}: raised button {var} overrides shared sizing/typography')
    for match in re.finditer(r'\b(DrawUiActionButton|DrawUiButtonIcon|DrawUiButton|DrawUiTabButton)\s*\(', clean):
        inventory.append(f'{relative}: {match.group(1)}')
    # Audit named action drawing functions, including dormant legacy/debug screens.
    for match in re.finditer(r'(?m)^\s*(?:static\s+|inline\s+)?void\s+(\w*(?:Button|Btn)\w*)\s*\([^;{}]*\)\s*\{', clean):
        start = match.end()
        depth, end = 1, start
        while end < len(clean) and depth:
            depth += (clean[end] == '{') - (clean[end] == '}')
            end += 1
        body = clean[start:end]
        name = match.group(1)
        if name in ('DrawUiActionButton', 'PushButtonDraw', 'HeroSelectButtonList'):  # hold hint / selectable hero content cards
            continue
        paints = re.search(r'\b(?:MemRect\w*|DrawImage\w*|DrawOptionPart\w*|DrawPixelPanel|DrawIcon|CenterText\w*)\s*\(', body)
        routes = re.search(r'\b(?:DrawUiActionButton|DrawUiButtonIcon|DrawUiButton|DrawTouchLargeButton|MenuButton|DrawButton|DrawTextButton)\s*\(', body)
        if paints and not routes:
            errors.append(f'{relative}: {name} paints a button outside the shared renderer')

output = ROOT / 'output/shared-buttons/source-inventory.txt'
output.parent.mkdir(parents=True, exist_ok=True)
output.write_text('\n'.join(inventory) + '\n', encoding='utf-8')
if errors:
    raise SystemExit('\n'.join(errors))
print(f'PASS all Classes sources: {len(inventory)} shared button references; no separate frame renderers')
