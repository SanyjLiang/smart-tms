#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/18 16:44:44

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
#ifndef _BRACKET_QUERY_
#define _BRACKET_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 挂车分页查询对象
 */
class BracketQuery : public PageQuery {

    DTO_INIT(BracketQuery, PageQuery);

    // 挂车车牌号
    API_DTO_FIELD_DEFAULT(String, bracket_no, ZH_WORDS_GETTER("bracket.field.bracket_no"));
    // 经营方式
    API_DTO_FIELD_DEFAULT(Int32, business_mode, ZH_WORDS_GETTER("bracket.field.business_mode"));
    // 审核状态
    API_DTO_FIELD_DEFAULT(Int32, audit_status, ZH_WORDS_GETTER("bracket.field.audit_status"));
    // 创建日期起
    API_DTO_FIELD_DEFAULT(String, create_date_begin, ZH_WORDS_GETTER("bracket.field.create_date_begin"));
};


#include OATPP_CODEGEN_END(DTO)
#endif // !_DRIVER_QUERY_