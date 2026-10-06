# 개발 환경 및 워크플로우

## 도구 탐색

Windows x64에서 Visual Studio의 C++ x64 빌드 도구와 Windows SDK, CMake 3.24 이상, Ninja를 사용한다. Visual Studio 2022를 우선 탐색하며, MSVC Developer PowerShell로 x64 컴파일러·링커·Windows SDK 환경을 초기화한다.

~~~powershell
.\tools\setup-tools-env.ps1
~~~

스크립트는 `vswhere`, Visual Studio·Qt Tools·일반 설치 폴더와 PATH에서 개발 도구를 찾고 `tools/tools.env`를 생성한다. Qt Tools에 포함된 CMake/Ninja도 사용할 수 있으며, 이 CLI 프로젝트의 빌드에는 Qt 라이브러리가 필요하지 않다.

| 환경 항목 | 용도 |
| --- | --- |
| `VS_DEV_SHELL` | Visual Studio x64 Developer PowerShell |
| `CMAKE`, `CMAKE_BIN` | CMake 실행 파일과 폴더 |
| `CTEST` | 탐색한 CMake와 같은 설치의 CTest |
| `NINJA`, `NINJA_BIN` | Ninja 실행 파일과 폴더 |
| `CLANG_FORMAT` | C++ 포맷 검사; 선택 도구 |
| `CPPCHECK` | C++ 정적 분석; 선택 도구 |
| `DUMP_ANALYZER` | Windows SDK의 x64 `cdb.exe`; 선택 도구 |

도구 경로가 환경 변수로 지정돼 있으면 탐색 시 우선 사용한다. 설치 경로를 변경하면 `setup-tools-env.ps1`을 다시 실행한다. `tools.env`는 로컬 경로만 담으며 Git에서 제외한다. 빌드·실행·검사 스크립트는 이 파일이 없으면 도구 탐색을 자동 실행한다.

## 빌드와 테스트

~~~powershell
.\tools\build-debug.ps1
.\tools\build-release.ps1
.\tools\build-debug.ps1 -App Method1
.\tools\build-release.ps1 -App Method2
.\tools\build-debug.ps1 -Test
.\tools\build-release.ps1 -Test
~~~

- `-App`은 `All`(기본값), `DataGeneration`, `Method1`, `Method2`를 선택한다.
- Debug와 Release는 각각 `Build/Debug`, `Build/Release`에서 Ninja로 빌드한다. 실행 파일·SDK DLL·PDB·`compile_commands.json`도 해당 폴더에 생성한다.
- 기본 빌드는 증분 빌드다. 컴파일러·도구·캐시 구성을 변경한 경우 `-Configure`로 CMake를 새로 구성한다.
- `-Test`는 테스트 프로그램도 빌드하고 처리 CPU·GPU 테스트 및 데이터 생성 입력·준비 테스트를 실행한다. GPU 테스트에는 Rigel이 지원하는 GPU·드라이버와 SDK 실행 조건이 필요하다. 데이터 생성 테스트는 GGEMS transport를 호출하지 않는다.
- MSVC의 `/showIncludes` 출력은 `VSLANG=1033`으로 통일한다. 빌드 후 Ninja에 실제 헤더 의존성이 기록됐는지 확인해 헤더 변경이 증분 빌드에 반영되도록 한다.
- MSVC runtime은 Debug `/MDd`, Release `/MD`로 연결한다. Release에도 PDB를 생성한다.

공통 진입점은 `tools/build.ps1 -Configuration Debug|Release`다. `-BuildDirectory`로 별도의 빌드 폴더를 지정할 수 있으며, 서로 다른 구성은 다른 폴더를 사용해야 한다.

## 실행

세 프로그램은 인자 없이 각 고정 Config를 읽는다. 실행 모드와 입력·출력·모델 경로, RAW 사양·재질, 촬영 및 전처리 설정을 JSON에서 관리한다.

| 실행 파일 | 고정 Config | 예제 실행 모드 |
| --- | --- | --- |
| `data_generation.exe` | `input/01_data_generation/config.json` | `generate` |
| `method1.exe` | `input/02_method_1/config.json` | `validate` |
| `method2.exe` | `input/03_method_2/config.json` | `validate` |

CMake의 저장소 경로를 사용하므로 다른 작업 디렉터리에서도 같은 Config를 읽는다. 상대 데이터 경로는 Config 폴더 기준이다. 저장소를 이동하면 다시 빌드한다. 실행용 Config를 복사하거나 Args를 입력할 필요 없다.

~~~powershell
.\tools\run-debug.ps1 -App DataGeneration
.\tools\run-debug.ps1 -App Method1
.\tools\run-release.ps1 -App Method2
# 빌드 후 직접 실행도 Args 없이 가능
.\Build\Debug\method1.exe
~~~

스크립트는 선택한 프로젝트를 먼저 빌드한다. `-SkipBuild`는 준비된 실행 파일을 사용한다. 진단·자동화용 `-ConfigPath`, `-ValidateOnly`, 데이터 생성의 `-PrepareOnly`, `-ShowHelp`도 지원하지만 VS Code 실행에는 필요 없다.

데이터 생성 예제 RAW는 `input/01_data_generation/material_volume.raw`에 배치했으며 중앙 공동이 입력 자체에 포함되어 있다. 01은 입력을 그대로 촬영하고 총 촬영 수는 광자 수 종류 × 시점 수다. 볼륨·결함·GT 생성은 [00 구현 계획](../00_volume_generation/README.md)에 정의한 추후 작업이다. 예제 RAW를 저장소에 포함하므로 빌드 중 외부 경로에 입력을 설치할 필요가 없다. 상세 입력·결과는 [데이터 생성 가이드](../01_data_generation/README.md)를 참고한다.

Method1·2의 예제 기본값은 모델 없이 실제 예제 영상의 형식·크기·기하 설정을 검증하는 `validate`다. 실제 추론은 사용자 학습 `.nrpd`와 전처리·기하 설정을 준비하고 `execution_mode`를 `infer`로 바꾼다. 모델 로딩과 검출은 `infer`에서 수행한다. 모델 조건은 [구현 및 실행 가이드](implementation.md)에 있다.

Rigel·NeuroR DLL은 실행 파일 옆에 배치한다. SDK에 포함된 `msvcp140.dll`, `vcomp140.dll`, `vcruntime140.dll`, `vcruntime140_1.dll`은 실행 폴더에서 제외하고 설치된 MSVC runtime을 사용한다. NeuroR 모델과 호환되는 GPU, 드라이버 및 SDK 라이선스 조건을 충족해야 한다.

## VS Code와 검사 도구

Microsoft C/C++ 확장에서 `DataGeneration Debug`, `Method1 Debug`, `Method2 Debug`를 선택하고 F5를 누르면 해당 프로젝트를 빌드하고 실행한다. `args`는 비어 있으며 Config 경로 입력창은 없다.

VS Code Task는 도구 탐색, 전체/메소드별 Debug 빌드, 전체 Release 빌드, 메소드별 Debug/Release 실행, 구성별 테스트와 C++ 검사를 제공한다. IntelliSense는 `Build/Debug/compile_commands.json`을 사용한다.

~~~powershell
.\tools\run-format-check.ps1
.\tools\run-cppcheck.ps1 -Configuration Debug
~~~

포맷 검사는 프로젝트 C++ 파일을 읽기 전용으로 검사한다. 정적 분석은 빌드의 compile database에서 프로젝트 소스만 선택하고 `third_party` 헤더의 벤더 경고를 제외한다. 분석에 필요한 도구가 없으면 해당 도구의 설치와 재탐색 방법을 출력한다.

프로젝트의 Config·입력 RAW·영상·사용자 모델은 `input/<projectname>/`, 결과와 런타임 로그는 `output/<projectname>/`에 둔다. 공통 파이프라인 테스트 로그는 `output/02_method_1/tests/logs/`, 데이터 생성 테스트 자료는 `output/01_data_generation/tests/`를 사용하며 성공한 테스트의 임시 RAW·실행 폴더는 자동 삭제한다. `Build/`, `tools/tools.env`, 사용자 모델·데이터, 결과, 로그는 생성물 또는 로컬 자료로 관리한다. `input`의 작은 RAW·TIFF 예제와 프로젝트별 실행용 Config는 저장소에 포함한다.
