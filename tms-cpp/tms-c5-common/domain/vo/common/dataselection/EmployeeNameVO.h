#ifndef _EMPLOYEE_NAME_VO_
#define _EMPLOYEE_NAME_VO_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/common/dataselection/EmployeeNameDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 人员名称分页显示JsonVO
 */
class EmployeeNamePageJsonVO : public JsonVO<EmployeeNamePageDTO::Wrapper>
{
	DTO_INIT(EmployeeNamePageJsonVO, JsonVO<EmployeeNamePageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_EMPLOYEE_NAME_VO_
