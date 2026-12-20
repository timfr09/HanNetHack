# HanNetHack · 한글 넷핵

[![최신 릴리스](https://img.shields.io/github/v/release/timfr09/HanNetHack?label=release)](https://github.com/timfr09/HanNetHack/releases/latest)
[![빌드 및 번역 검사](https://github.com/timfr09/HanNetHack/actions/workflows/build.yml/badge.svg?branch=HanNetHack-5.0)](https://github.com/timfr09/HanNetHack/actions/workflows/build.yml)
[![라이선스](https://img.shields.io/badge/license-NGPL-green)](dat/license)

**HanNetHack**은 고전 로그라이크 [NetHack](https://www.nethack.org/) 5.0의 비공식 한국어판입니다. 던전을 탐험하며 한글로 두루마리를 읽고, 몬스터의 이름을 찾아보고, 원하는 물건을 빌어 보세요.

**[Windows x64 ZIP 다운로드](https://github.com/timfr09/HanNetHack/releases/latest/download/nethack-501-win-x64.zip)** · [릴리스 노트와 체크섬](https://github.com/timfr09/HanNetHack/releases/latest) · [글꼴 설정](doc/fonts-ko.md) · [버그·오역 제보](https://github.com/timfr09/HanNetHack/issues)

[![Linux Qt 한글판의 타일 지도와 캐릭터 상태, 메시지 창](doc/screenshot-qt.png)](doc/screenshot-qt.png)

*Linux Qt 5 한글판에서 마법사 모드로 던전 지도를 펼친 모습입니다. [일반 플레이와 소지품 창](doc/screenshot-qt-inventory.png)도 확인해 보세요.*

## 시작하기

| 환경 | 실행 방법 |
| --- | --- |
| Windows x64 | ZIP을 풀고 타일 화면은 **NetHackW.exe**, 콘솔은 **NetHack.exe**를 실행하세요. |
| Linux | 아래 명령으로 Qt를 빌드하거나 [터미널 빌드 안내](doc/build-environments.md)를 따라 하세요. |
| Nintendo 3DS | [devkitARM 빌드 방법](sys/3ds/README.md)과 [SD 카드 설치 및 조작법](sys/3ds/README.3ds)을 참고하세요. |

릴리스의 실행 파일은 Windows용입니다. Linux Qt와 3DS는 소스에서 빌드합니다. 기존에 플레이하던 분은 업데이트 전에 저장 폴더를 백업하세요.

<details>
<summary>Windows 타일 화면 보기</summary>

![Windows 한글판 타일 화면](doc/screenshot-win.png)

</details>

### 한글로 플레이하기

- **명령어** — `i`로 소지품을 엽니다. `#`으로 확장 명령을 열면 `소지품`과 `inventory` 어느 쪽으로도 찾을 수 있습니다. `?`를 누르면 도움말이 열립니다.
- **이름 입력** — 소원을 빌 때는 물건 이름을, 학살이나 변신 대상을 고를 때는 몬스터 이름을 한글로 입력할 수 있습니다.
- **글꼴** — Qt의 **게임 → Qt 설정…**에서 메시지, 상태, 메뉴, 텍스트 창의 글꼴과 크기를 바꿀 수 있습니다. 글자가 네모로 보이면 [환경별 한글 글꼴 안내](doc/fonts-ko.md)를 확인하세요.
- **언어** — 기본 언어는 한국어입니다. 영어로 바꾸려면 Windows의 `%USERPROFILE%\NetHack\.nethackrc` 또는 Linux의 `~/.nethackrc`에 `OPTIONS=language:en`을 설정하세요. 한국어는 `OPTIONS=language:ko`입니다.

### Linux에서 Qt 5 빌드하기

Debian·Ubuntu의 새 작업 폴더에서 다음 명령을 실행하세요. 한글 글꼴이 없다면 `fonts-noto-cjk`도 설치하세요.

```bash
sudo apt install git build-essential flex bison libfl-dev libbz2-dev zlib1g-dev \
  libncurses-dev xfonts-utils groff-base pkg-config uuid-dev gettext python3 qtbase5-dev qtmultimedia5-dev
git clone https://github.com/timfr09/HanNetHack.git
cd HanNetHack
sh sys/unix/setup.sh sys/unix/hints/linux.501
make -C po compile
make WANT_WIN_QT=1 WANT_WIN_QT5=1 MOCPATH=/usr/lib/qt5/bin/moc all
make WANT_WIN_QT=1 WANT_WIN_QT5=1 MOCPATH=/usr/lib/qt5/bin/moc install
HACKDIR="$PWD/playground" ./playground/nethack -wQt
```

빌드는 `-j` 없이 순서대로 실행하세요. 이미 설치한 게임을 갱신할 때는 저장 파일을 보호하기 위해 `make install` 대신 같은 옵션으로 `make update`를 실행하세요.

## 번역과 개발에 참여하기

기준 브랜치는 [`HanNetHack-5.0`](https://github.com/timfr09/HanNetHack/tree/HanNetHack-5.0)입니다. [원작의 NetHack-5.0 브랜치](https://github.com/NetHack/NetHack/tree/NetHack-5.0)를 따라가며, 릴리스 태그의 `ko.N`은 같은 원작 버전에서 한국어판이 배포된 순서입니다.

| 작업 | 참고 자료 |
| --- | --- |
| 오역·오류 제보 | [이슈 등록](https://github.com/timfr09/HanNetHack/issues/new) 시 버전, 실행 환경, 원문이나 화면을 함께 알려 주세요. |
| 메시지 번역 | [번역 시작하기](po/README.md) · [문체와 조사 규칙](po/TRANSLATION_GUIDE_KO.md) · [번역 및 검증 절차](po/TRANSLATION_PROCESS.md) |
| 도움말·백과사전·Lua | [한국어 데이터](dat/locale/ko/) · [번역 시스템 구조](po/I18N_SYSTEM.md) |
| 빌드·유지보수 | [Linux·MinGW·MSVC](doc/build-environments.md) · [Windows 빌드](sys/windows/build-hannethack.txt) · [업스트림 병합](doc/i18n-upstream-merge.md) |

게임 메시지는 [`po/ko_manual.po`](po/ko_manual.po)에서 수정합니다. `make -C po compile`로 번역을 컴파일한 뒤 게임을 다시 빌드하면 `nhdat`에 포함됩니다. PR을 열기 전에 `./scripts/translation-preflight.sh`로 검사하세요.

## About HanNetHack

HanNetHack is an unofficial Korean localization of [NetHack](https://github.com/NetHack/NetHack) 5.0, maintained independently of the NetHack DevTeam. [Download the Windows x64 build](https://github.com/timfr09/HanNetHack/releases/latest) or build from source. Korean is enabled by default. Set `OPTIONS=language:en` in `.nethackrc` for English. [Issues](https://github.com/timfr09/HanNetHack/issues) are welcome in Korean or English.

Original game by the NetHack DevTeam · Korean localization by HanNetHack contributors · [NetHack General Public License](dat/license)
