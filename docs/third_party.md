# Third-party SDKs

| SDK | 경로 | 버전 확인 |
| --- | --- | --- |
| Rigel | [Third_Party/Rigel](../Third_Party/Rigel/) | 설치 패키지 `5.0.0.4160`, import library binary version `500`, MSVC `v142` |
| NeuroR | [Third_Party/NeuroR](../Third_Party/NeuroR/) | Release runtime의 `nrt::get_version_str()` 반환값: `NRT_VERSION_5_0_0` |

Rigel은 2026-10-07에 로컬 설치 경로 `C:\Radviz\RIL\5.0`의 패키지 `5.0.0.4160`으로 갱신했다. 버전은 Windows 설치 프로그램 등록 정보의 `DisplayVersion`으로 확인했다. `include`·`lib`·`bin`을 함께 동기화하고 새 설치본에 없는 기존 파일은 SDK에서 제외했다. NeuroR은 SEC-LinacX-Viewer의 벤더 패키지에서 복사한 버전을 사용한다. 벤더 헤더·라이브러리·바이너리의 폴더 구조를 유지한다. 벤더 API 문서와 PDF는 내부 자산과 상대 링크 구조를 함께 유지해 `Docs/third_party`로 옮겨 관리한다. Rigel 설치본의 `docs`는 `Docs/third_party/Rigel/api`에, RapidXML 안내는 `Docs/third_party/Rigel/rapidxml`에 둔다. SDK 연결과 런타임 배치는 저장소 루트의 [Sdk.cmake](../Sdk.cmake)에서 관리한다. SDK를 교체할 때 헤더·import library·DLL의 버전을 함께 맞춘다.

| 벤더 문서 | 위치 |
| --- | --- |
| Rigel API | [Docs/third_party/Rigel/api/index.html](third_party/Rigel/api/index.html) |
| NeuroR API | [Docs/third_party/NeuroR/api/index.html](third_party/NeuroR/api/index.html) |
| Rigel Imaging Library PDF | [Docs/third_party/Rigel/Rigel-Imaging-Library.pdf](third_party/Rigel/Rigel-Imaging-Library.pdf) |
| Rigel에 포함된 RapidXML 안내 | [사용 설명서](third_party/Rigel/rapidxml/manual.html), [라이선스 원문](third_party/Rigel/rapidxml/license.txt) |

`Sdk.cmake`는 Rigel의 Debug `*_500d_v142.lib`·Release `*_500_v142.lib`, RigelSim의 `RigelSimd.lib`·`RigelSim.lib`, NeuroR의 `nrt_d.lib`·`nrt.lib`를 연결한다. NeuroR의 벤더 헤더 폴더명 `lnclude`는 원본 그대로 유지한다. 빌드할 때 SDK DLL과 런타임 자료를 실행 파일 옆에 배치하며, MSVC runtime은 시스템에 설치된 버전을 사용한다. 상세 실행 환경은 [개발 가이드](development.md)를 참고한다.

[.gitattributes](../.gitattributes)는 SDK 바이너리·import library와 벤더 PDF를 Git LFS 대상으로 지정한다. Git 저장소로 관리할 때 Git LFS를 설치·설정한 뒤 SDK를 추가한다.
