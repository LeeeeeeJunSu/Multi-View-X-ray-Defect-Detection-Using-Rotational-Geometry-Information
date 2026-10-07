#pragma once
#include "RigelCore/RgString.h"
#include <memory>
#include <string>

namespace rg
{
namespace rvs
{
/** @brief QA 표시 설정 조회 결과. @ingroup Pipeline */
struct StudioQaMonitorViewLoad
{
    std::string Payload; ///< 해당 scope의 UTF-8 설정 또는 빈 값.
    std::string
        Error; ///< 손상·읽기 오류 또는 view-unsaved 코드. 후자는 앱에 보존된 미저장 Payload이며 재시도할 수 있다.
};
/** @brief 사용자 표시 설정만 저장하는 저장소다. 원본 QA 저장소와 독립이다. @ingroup Pipeline */
class RIGELVISIONSTUDIO_API StudioQaMonitorViewStore final
{
  public:
    /** @param path 사용자 설정 파일. 빈 값은 configuration.json의 형제 경로. */ explicit StudioQaMonitorViewStore(
        String path = L"");
    /** @param scope canonical root 조합. @return 독립 값 또는 오류. */ StudioQaMonitorViewLoad load(
        const std::string &scope) const;
    /** @param scope 저장할 scope. @param payload 검증된 UTF-8 표시 설정. @param reset 손상 원본 교체를 명시 허용.
     * @return 성공 시 빈 문자열, 실패 시 진단. 잠금 경합은 기다리지 않고 재시도하게 한다. */
    std::string save(const std::string &scope, const std::string &payload, bool reset = false) const;
    /** @return 설정 파일 경로. */ const String &path() const;

  private:
    struct State;
    std::shared_ptr<State> state_;
    String path_;
};
} // namespace rvs
} // namespace rg
