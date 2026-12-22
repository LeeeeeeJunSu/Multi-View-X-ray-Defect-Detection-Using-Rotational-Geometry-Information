# Third-party SDKs

| SDK | 경로 | 구성과 버전 |
| --- | --- | --- |
| Rigel | [Third_Party/Rigel](../Third_Party/Rigel/) | 설치 패키지 `5.0.0.4160`, import library binary version `500`, MSVC `v142` |
| NeuroR | [Third_Party/NeuroR](../Third_Party/NeuroR/) | 저장소의 기본 구성은 `lnclude`, `lib`, `bin`이다. 호환되는 외부 SDK 경로는 `NEUROR_ROOT`로 지정한다. |

Neuro-T Engine 5.0.3 모델을 사용할 때는 호환되는 NeuroR SDK를 별도로 준비한다. 기존 폴더에 파일을 섞어 복사하지 않고 [개발 가이드](development.md)에 따라 빌드 캐시에서 SDK를 선택할 수 있다.

[Sdk.cmake](../Sdk.cmake)가 각 구성의 헤더, 링크 라이브러리와 런타임 위치를 확인한다. 빌드 대상, 학습 엔진과 SDK 버전을 함께 확인한다.

| 벤더 문서 | 위치 |
| --- | --- |
| Rigel API | [docs/third_party/Rigel/api/index.html](third_party/Rigel/api/index.html) |
| NeuroR API | [docs/third_party/NeuroR/api/index.html](third_party/NeuroR/api/index.html) |
| Rigel Imaging Library PDF | [docs/third_party/Rigel/Rigel-Imaging-Library.pdf](third_party/Rigel/Rigel-Imaging-Library.pdf) |
| Rigel에 포함된 RapidXML 안내 | [사용 설명서](third_party/Rigel/rapidxml/manual.html), [라이선스 원문](third_party/Rigel/rapidxml/license.txt) |

`Sdk.cmake`는 Rigel의 Debug `*_500d_v142.lib`·Release `*_500_v142.lib`, RigelSim의 `RigelSimd.lib`·`RigelSim.lib`를 연결한다. NeuroR은 기존 `lnclude`·`lib/nrt_d.lib`·`lib/nrt.lib`·`bin` 구조와 공식 설치본의 `include`·`lib/Debug`·`lib/Release` 구조를 지원한다. 5.0.3 설치본은 두 구성 모두 `nrt.lib`·`nrt.dll` 이름을 사용하며, 빌드 구성에 맞는 디렉터리 전체를 실행 파일 옆에 배치한다. 기존 SDK의 벤더 헤더 폴더명 `lnclude`는 원본 그대로 유지한다. MSVC runtime은 시스템에 설치된 버전을 사용한다. 상세 실행 환경은 [개발 가이드](development.md)를 참고한다.

[.gitattributes](../.gitattributes)는 SDK 바이너리·import library와 벤더 PDF를 Git LFS 대상으로 지정한다. Git 저장소로 관리할 때 Git LFS를 설치·설정한 뒤 SDK를 추가한다.
