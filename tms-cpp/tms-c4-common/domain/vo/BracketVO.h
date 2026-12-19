#ifndef _Bracket_VO_
#define _Bracket_VO_

#include "../GlobalInclude.h"
#include "domain/dto/BracketDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 挂车分页显示JsonVO
 */
class BracketPageJsonVO : public JsonVO<BracketPageDTO::Wrapper> {
	DTO_INIT(BracketPageJsonVO, JsonVO<BracketPageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_Bracket_VO_