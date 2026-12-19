#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: ATMLuck
 @Date: 2026/11/19 23:56:59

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

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class TrailerDTO : public oatpp::DTO
{
    DTO_INIT(TrailerDTO, DTO);

    API_DTO_FIELD(Int64, bracketId, ZH_WORDS_GETTER("trailer.query-field.bracketId"), true, 1001);
    API_DTO_FIELD(String, bracketNo, ZH_WORDS_GETTER("trailer.query-field.bracketNo"), true, u8"\u8C6BA1234\u6302");
    API_DTO_FIELD(String, shorthandCode, ZH_WORDS_GETTER("trailer.query-field.shorthandCode"), false, "YA1234");
    API_DTO_FIELD(Int64, managerId, ZH_WORDS_GETTER("trailer.query-field.managerId"), false, 16);
    API_DTO_FIELD(String, managerName, ZH_WORDS_GETTER("trailer.query-field.managerName"), false, "Lin Wei");
    API_DTO_FIELD(Int32, businessMode, ZH_WORDS_GETTER("trailer.query-field.businessMode"), false, 1);
    API_DTO_FIELD(String, type, ZH_WORDS_GETTER("trailer.query-field.type"), false, "TMS-40");
    API_DTO_FIELD(Float64, weight, ZH_WORDS_GETTER("trailer.query-field.weight"), false, 6800.5);
    API_DTO_FIELD(Float64, tonnage, ZH_WORDS_GETTER("trailer.query-field.tonnage"), false, 32000);
    API_DTO_FIELD(Int32, auditStatus, ZH_WORDS_GETTER("trailer.query-field.auditStatus"), false, 2);
    API_DTO_FIELD(String, commercialExpireTime, ZH_WORDS_GETTER("trailer.query-field.commercialExpireTime"), false, "2027-06-30");
    API_DTO_FIELD(String, compulsoryTrafficExpireTime, ZH_WORDS_GETTER("trailer.query-field.compulsoryTrafficExpireTime"), false, "2027-06-30");
    API_DTO_FIELD(String, createUserName, ZH_WORDS_GETTER("trailer.query-field.createUserName"), false, "Chen Yu");
    API_DTO_FIELD(Int32, createUserType, ZH_WORDS_GETTER("trailer.query-field.createUserType"), false, 1);
    API_DTO_FIELD(String, createTime, ZH_WORDS_GETTER("trailer.query-field.createTime"), false, "2026-06-01 09:30:00");
};

class TrailerPageDTO : public PageDTO<TrailerDTO::Wrapper>
{
    DTO_INIT(TrailerPageDTO, PageDTO<TrailerDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
