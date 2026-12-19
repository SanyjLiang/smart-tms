#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2023/02/16 17:02:58

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

	  https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#ifndef _WAYBILLVO_H_
#define _WAYBILLVO_H_
#include "../../../GlobalInclude.h"
#include "../../../dto/Celine/waybill/WaybillLoadUnloadDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 定义一个运单数据对象
 */
class WaybillDTO : public WaybillLoadUnloadDTO
{
	DTO_INIT(WaybillDTO, WaybillLoadUnloadDTO);
    //运单状态
    API_DTO_FIELD_DEFAULT(Int32,status,ZH_WORDS_GETTER("waybill.field.status"));
};

//修改运单响应VO
class WaybillJsonVO:public JsonVO<WaybillDTO::Wrapper>{
    //本类名加父类名
    DTO_INIT(WaybillJsonVO,JsonVO<WaybillDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILLVO_H_