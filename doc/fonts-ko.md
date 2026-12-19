# 한글 글꼴 설정

## Qt

게임 메뉴의 **Qt 설정…**(macOS에서는 환경설정)을 엽니다. 메시지, 상태, 메뉴, 텍스트 창마다 설치된 글꼴과 크기(6~50pt)를 고를 수 있습니다. **자동**은 한글 모드에서 한글을 지원하는 글꼴을 우선 사용합니다. 크기를 6pt 아래로 내리면 공통 **기본 크기**를 따릅니다.

바꾼 영역의 글꼴로 예시 문장이 표시됩니다. 예시에 마우스를 올리면 실제 글꼴 이름이 보입니다. 메시지와 상태는 즉시 바뀌며 메뉴와 텍스트 창은 다음에 열 때 확인할 수 있습니다. 선택은 사용자별 Qt 설정에 저장됩니다. **글꼴 초기화**는 Qt에 저장한 글꼴과 크기를 지우며 타일 설정과 게임 설정 파일은 유지합니다.

## Qt, Windows GUI, X11(Xft) 공통 옵션

Linux에서는 `~/.nethackrc`, Windows에서는 `%USERPROFILE%\NetHack\.nethackrc`에 필요한 줄만 추가한 뒤 게임을 다시 실행하세요. 글꼴 이름은 컴퓨터에 설치된 이름으로 바꾸세요.

```ini
OPTIONS=font_message:Noto Sans CJK KR,font_size_message:15
OPTIONS=font_status:Noto Sans CJK KR,font_size_status:11
OPTIONS=font_menu:Noto Sans CJK KR,font_size_menu:14
OPTIONS=font_text:Noto Sans Mono CJK KR,font_size_text:13
```

- Qt에서는 파일에 지정한 항목만 잠깁니다. 해당 옵션을 지우고 다시 실행하면 Qt에서 선택할 수 있습니다.
- Windows GUI는 3~20pt를 지원합니다. 한글 모드에서 글꼴을 지정하지 않으면 맑은 고딕과 굴림체(텍스트 창)를 요청합니다. 예를 들어 `OPTIONS=font_message:Malgun Gothic,font_size_message:14`를 쓸 수 있습니다.
- X11(Xft)은 6~50pt를 사용합니다. 선택한 글꼴에 한글이 없으면 시스템에서 한글 글꼴을 다시 찾습니다. Linux에서 글자가 네모로 보이면 Noto CJK 등 한글 글꼴을 설치하고 다시 실행하세요.
- 지도는 문자 칸과 타일 크기를 유지하기 위해 별도로 처리합니다. Qt의 문자 지도에는 기존 `font_map`을 사용하세요.

## 터미널과 3DS

TTY, Curses, Windows 콘솔은 터미널 앱의 프로필에서 한글을 지원하는 고정폭 글꼴과 크기를 선택하세요. 한글 한 글자가 영문 두 칸에 맞는지 확인하면 됩니다. 3DS는 고정 크기 비트맵 글꼴을 사용하며 실행 중 글꼴 변경을 지원하지 않습니다.
