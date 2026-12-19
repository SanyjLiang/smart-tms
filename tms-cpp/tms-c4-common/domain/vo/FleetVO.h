#ifndef _FLEET_VO_
#define _FLEET_VO_

#include "../GlobalInclude.h"
#include "domain/dto/FleetDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 挂车分页显示JsonVO
 */
class FleetPageJsonVO : public JsonVO<FleetPageDTO::Wrapper> {
	DTO_INIT(FleetPageJsonVO, JsonVO<FleetPageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_FLEET_VO_