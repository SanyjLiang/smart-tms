#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4 team
 @Date: 2026/11/18
*/
#ifndef _OWNER_QUERY_H_
#define _OWNER_QUERY_H_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include <algorithm>

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

class OwnerQuery : public PageQuery
{
    DTO_INIT(OwnerQuery, PageQuery);

    DTO_FIELD(String, consignor, "consignor");
    DTO_FIELD_INFO(consignor) {
        info->description = ZH_WORDS_GETTER("owner.field.ownerName");
    }

public:
    std::string validate()
    {
        if (!pageIndex || pageIndex < 1)
            return "pageIndex invalidate.";
        if (!pageSize || pageSize < 1)
            return "pageSize invalidate.";
        // MySQL VARCHAR limits characters, while UTF-8 strings store bytes.
        if (consignor && std::count_if(consignor->begin(), consignor->end(),
            [](unsigned char ch) { return (ch & 0xC0) != 0x80; }) > 50)
            return "consignor invalidate.";
        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_OWNER_QUERY_H_
