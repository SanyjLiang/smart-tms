#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Li
 @Date: 2026/11/28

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
#ifndef TMS_C5_COMMON_MINE_AGREEMENT_QUERY_H
#define TMS_C5_COMMON_MINE_AGREEMENT_QUERY_H

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class AgreementQuery : public oatpp::DTO
{
    DTO_INIT(AgreementQuery, DTO);
public:
	// The c8 contract has no request parameter for the agreement endpoints,
	// the method is kept for the controller call and always succeeds.
	std::string validate() const
	{
		return "";
	}

};

#include OATPP_CODEGEN_END(DTO)

#endif // !TMS_C5_COMMON_MINE_AGREEMENT_QUERY_H
