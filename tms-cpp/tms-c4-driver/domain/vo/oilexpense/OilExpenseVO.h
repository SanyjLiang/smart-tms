#pragma once


#ifndef _OILEXPENSE_VO_
#define _OILEXPENSE_VO_
#include "../../GlobalInclude.h"
#include "../../dto/oilexpense/OilExpenseDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)


/**
 * 定义一个用户信息显示JsonVO对象，用于响应给客户端
 */
class OilExpenseJsonVO : public JsonVO<OilExpenseDTO::Wrapper> {
	DTO_INIT(OilExpenseJsonVO, JsonVO<OilExpenseDTO::Wrapper>);
};



#include OATPP_CODEGEN_END(DTO)
#endif // !_OILEXPENSE_VO_

