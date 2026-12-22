# Third-party SDKs

| SDK | 경로 | 구성과 버전 |
| --- | --- | --- |
| Rigel | [Third_Party/Rigel](../Third_Party/Rigel/) | 설치 패키지 `5.0.0.4160`, import library binary version `500`, MSVC `v142` |
| NeuroR | [Third_Party/NeuroR](../Third_Party/NeuroR/) | 5.0.3. 헤더는 `include`에, 라이브러리와 DLL은 `lib/Debug`와 `lib/Release`에 있다. |

기본 빌드는 저장소에 포함된 NeuroR 5.0.3을 사용한다. 복제 후 `git lfs pull`로 바이너리를 받은 뒤 CMake를 구성한다. 다른 SDK를 사용하려면 [개발 가이드](development.md)에 따라 `NEUROR_ROOT`를 지정한다. Neuro-T 학습 엔진과 실행에 필요한 라이선스는 별도로 준비한다.

[Sdk.cmake](../Sdk.cmake)가 각 구성의 헤더, 링크 라이브러리와 런타임 위치를 확인한다. 빌드 대상, 학습 엔진과 SDK 버전을 함께 확인한다.

| 벤더 문서 | 위치 |
| --- | --- |
| Rigel API | [docs/third_party/Rigel/api/index.html](third_party/Rigel/api/index.html) |
| NeuroR API | [docs/third_party/NeuroR/api/index.html](third_party/NeuroR/api/index.html) |
| Rigel Imaging Library PDF | [docs/third_party/Rigel/Rigel-Imaging-Library.pdf](third_party/Rigel/Rigel-Imaging-Library.pdf) |
| Rigel에 포함된 RapidXML 안내 | [사용 설명서](third_party/Rigel/rapidxml/manual.html), [라이선스 원문](third_party/Rigel/rapidxml/license.txt) |

`Sdk.cmake`는 Rigel의 Debug `*_500d_v142.lib`·Release `*_500_v142.lib`, RigelSim의 `RigelSimd.lib`·`RigelSim.lib`를 연결한다. NeuroR은 두 구성 모두 `nrt.lib`와 `nrt.dll`을 사용한다. 빌드 구성에 맞는 디렉터리의 파일을 실행 파일 옆에 배치한다. MSVC runtime은 시스템에 설치된 버전을 사용한다. 상세 실행 환경은 [개발 가이드](development.md)를 참고한다.

[.gitattributes](../.gitattributes)는 SDK 바이너리·import library와 벤더 PDF를 Git LFS 대상으로 지정한다. Git 저장소로 관리할 때 Git LFS를 설치·설정한 뒤 SDK를 추가한다.
