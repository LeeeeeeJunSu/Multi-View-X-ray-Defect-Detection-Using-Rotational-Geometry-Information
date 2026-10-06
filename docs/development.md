# 개발 환경 및 워크플로우

## 도구 탐색

Windows x64에서 Visual Studio의 C++ x64 빌드 도구와 Windows SDK, CMake 3.24 이상, Ninja를 사용한다. Visual Studio 2022를 우선 탐색하며, MSVC Developer PowerShell로 x64 컴파일러·링커·Windows SDK 환경을 초기화한다.

~~~powershell
.\Tools\setup-tools-env.ps1
~~~

스크립트는 `vswhere`, Visual Studio·Qt Tools·일반 설치 폴더와 PATH에서 개발 도구를 찾고 `Tools/tools.env`를 생성한다. Qt Tools에 포함된 CMake/Ninja도 사용할 수 있으며, 이 CLI 프로젝트의 빌드에는 Qt 라이브러리가 필요하지 않다.

| 환경 항목 | 용도 |
| --- | --- |
| `VS_DEV_SHELL` | Visual Studio x64 Developer PowerShell |
| `CMAKE`, `CMAKE_BIN` | CMake 실행 파일과 폴더 |
| `NINJA`, `NINJA_BIN` | Ninja 실행 파일과 폴더 |
| `CLANG_FORMAT` | C++ 포맷 검사; 선택 도구 |
| `CPPCHECK` | C++ 정적 분석; 선택 도구 |
| `DUMP_ANALYZER` | Windows SDK의 x64 `cdb.exe`; 선택 도구 |

도구 경로가 환경 변수로 지정돼 있으면 탐색 시 우선 사용한다. 설치 경로를 변경하면 `setup-tools-env.ps1`을 다시 실행한다. `tools.env`는 로컬 경로만 담으며 Git에서 제외한다. 빌드·실행·검사 스크립트는 이 파일이 없으면 도구 탐색을 자동 실행한다.

## 빌드

[CMakeLists.txt](../CMakeLists.txt)는 `Implement` 아래의 구현과 공통 라이브러리를 구성한다. [Sdk.cmake](../Sdk.cmake)는 SDK import library의 Debug/Release 연결과 실행 폴더의 런타임 배치를 함께 관리한다. CMake 구성 파일은 저장소 루트의 이 두 파일에서 관리하며 SDK 자체의 벤더 구조는 유지한다. SDK 폴더와 버전은 [SDK 관리 문서](third_party.md)를 참고한다.

~~~powershell
.\Tools\build-debug.ps1
.\Tools\build-release.ps1
.\Tools\build-debug.ps1 -App VolumeGeneration
.\Tools\build-release.ps1 -App DataGeneration
.\Tools\build-debug.ps1 -App Method1
.\Tools\build-release.ps1 -App Method2
.\Tools\build-release.ps1 -App AnalysisVisualization
~~~

- `-App`은 `All`(기본값), `VolumeGeneration`, `DataGeneration`, `Method1`, `Method2`, `AnalysisVisualization`을 선택한다.
- Debug와 Release는 각각 `Build/Debug`, `Build/Release`에서 Ninja로 빌드한다. 실행 파일·SDK DLL·PDB·`compile_commands.json`도 해당 폴더에 생성한다.
- 기본 빌드는 증분 빌드다. 기존 CMake 캐시의 소스 구조 표시 `XRAY_SOURCE_LAYOUT` 또는 저장소 경로가 현재와 다르면 자동으로 `--fresh` 재구성한다. 컴파일러·도구를 바꾸거나 다른 generator/configuration의 캐시를 사용할 때는 `-Configure`로 새로 구성한다.
- MSVC의 `/showIncludes` 출력은 `VSLANG=1033`으로 통일한다. 빌드 후 Ninja에 실제 헤더 의존성이 기록됐는지 확인해 헤더 변경이 증분 빌드에 반영되도록 한다.
- MSVC runtime은 Debug `/MDd`, Release `/MD`로 연결한다. Release에도 PDB를 생성한다.

공통 진입점은 `Tools/build.ps1 -Configuration Debug|Release`다. `-BuildDirectory`로 별도의 빌드 폴더를 지정할 수 있으며, 서로 다른 구성은 다른 폴더를 사용해야 한다.

## 실행

다섯 프로그램은 인자 없이 각 고정 Config를 읽는다. 실행 모드와 입력·출력·모델 경로, 볼륨 생성 조건, RAW 사양·재질, 촬영 및 전처리·분석 설정을 JSON에서 관리한다.

| 실행 파일 | 고정 Config | 예제 실행 모드 |
| --- | --- | --- |
| `volume_generation.exe` | `Data/input/volume_generation/config.json` | `generate` |
| `data_generation.exe` | `Data/input/data_generation/config.json` | `generate` |
| `method1.exe` | `Data/input/method_1/config.json` | `validate` |
| `method2.exe` | `Data/input/method_2/config.json` | `validate` |
| `analysis_visualization.exe` | `Data/input/analysis_visualization/config.json` | `analyze` |

CMake의 저장소 경로를 사용하므로 다른 작업 디렉터리에서도 같은 Config를 읽는다. 상대 데이터 경로는 Config 폴더 기준이다. 저장소를 이동하면 다시 빌드한다. 실행용 Config를 복사하거나 Args를 입력할 필요 없다.

~~~powershell
.\Tools\run-debug.ps1 -App VolumeGeneration
.\Tools\run-debug.ps1 -App DataGeneration
.\Tools\run-debug.ps1 -App Method1
.\Tools\run-release.ps1 -App Method2
.\Tools\run-release.ps1 -App AnalysisVisualization
# 빌드 후 직접 실행도 Args 없이 가능
.\Build\Debug\method1.exe
~~~

스크립트는 선택한 프로젝트를 먼저 빌드한다. `-SkipBuild`는 준비된 실행 파일을 사용한다. 진단·자동화용 `-ConfigPath`, `-ValidateOnly`, 데이터 생성의 `-PrepareOnly`, `-ShowHelp`도 지원하지만 VS Code 실행에는 필요 없다.

기본 흐름은 볼륨 생성 실행 후 데이터 생성 실행이다. 볼륨 생성은 볼륨·공간 정보·3D 결함 위치와 `latest.json` 목록을 생성하고, 데이터 생성은 그 목록을 촬영한다. 총 촬영 수는 볼륨별 시점 수 합계 × 광자 수 종류다. `volumes[].view_count`가 없으면 공통 `acquisition.view_count`를 사용한다. 외부 RAW를 촬영하려면 `volumes` 배열에 실제 파일 경로와 볼륨 사양을 지정한다. 상세 계약은 [볼륨 생성 가이드](volume_generation.md)와 [데이터 생성 가이드](data_generation.md)를 참고한다.

Method1·2의 기본값은 모델 없이 완료된 데이터 생성 촬영 목록·영상·기하를 검증하는 `validate`다. `data_generation_directory`는 특정 데이터 생성 실행 폴더 또는 출력 루트이고, `projection_image`로 누적/정규화 영상을 선택한다. TIFF·GT를 입력 폴더로 복사하지 않는다. 실제 추론은 사용자 학습 `.nrpd`와 모델 전처리·클래스·CAM 조건을 준비하고 `execution_mode`를 `infer`로 바꾼다. 모델 조건은 [구현 가이드](implementation.md)에 있다.

분석 및 시각화의 `analyze`는 완료된 메소드 결과와 원본 데이터 생성의 GT를 비교한다. 기본 `validate` 메소드 실행으로는 분석 결과를 만들 수 없다. 먼저 실제 모델로 `infer`를 완료해야 하며 실패·부분·검증 결과와 원본 촬영이 다른 결과는 거부한다. 출력 루트의 `latest.json`은 마지막 완료 실행을 선택하므로 반복 실험을 고정할 때는 각 단계의 특정 실행 폴더를 지정한다.

Rigel·NeuroR DLL은 실행 파일 옆에 배치한다. SDK에 포함된 `msvcp140.dll`, `vcomp140.dll`, `vcruntime140.dll`, `vcruntime140_1.dll`은 실행 폴더에서 제외하고 설치된 MSVC runtime을 사용한다. NeuroR 모델과 호환되는 GPU, 드라이버 및 SDK 라이선스 조건을 충족해야 한다.

## VS Code와 검사 도구

Microsoft C/C++ 확장에서 `VolumeGeneration Debug`, `DataGeneration Debug`, `Method1 Debug`, `Method2 Debug`, `AnalysisVisualization Debug`를 선택하고 F5를 누르면 해당 프로젝트를 빌드하고 실행한다. `args`는 비어 있으며 Config 경로 입력창은 없다.

실행 설정은 [.vscode/launch.json](../.vscode/launch.json), 빌드·실행 Task는 [.vscode/tasks.json](../.vscode/tasks.json), 편집기 설정은 [.vscode/settings.json](../.vscode/settings.json)에 있다. 디버그 작업 디렉터리는 각 `Data/input/<stage>`이며 실행 파일은 `Build/Debug`에서 사용한다.

VS Code Task는 도구 탐색, 전체/프로젝트별 Debug 빌드, 전체 Release 빌드, 볼륨·데이터 생성 Release 실행 및 설정 검증, 메소드별 Debug/Release 실행과 C++ 검사를 제공한다. IntelliSense는 `Build/Debug/compile_commands.json`을 사용한다.

~~~powershell
.\Tools\run-format-check.ps1
.\Tools\run-cppcheck.ps1 -Configuration Debug
~~~

포맷 검사는 프로젝트 C++ 파일을 읽기 전용으로 검사한다. 정적 분석은 빌드의 compile database에서 프로젝트 소스만 선택하고 `Third_Party` 헤더의 벤더 경고를 제외한다. 분석에 필요한 도구가 없으면 해당 도구의 설치와 재탐색 방법을 출력한다.

각 `Data/input/<stage>/`에는 저장소에 포함된 실행용 `config.json`만 둔다. 외부 RAW·GT·사용자 모델은 입력 폴더 밖에 보관하고 Config의 파일 경로로 지정한다. 메소드 기본 `model_path`는 저장소의 `models/anomaly.nrpd`·`models/segmentation.nrpd`를 가리키며 다른 위치로 변경할 수 있다. 모델 파일은 제공하지 않는다. 결과와 런타임 로그는 `Data/output/<stage>/`에 둔다. `Build/`, `Tools/tools.env`, `models/`, 결과와 로그는 생성물 또는 로컬 자료로 관리한다.
