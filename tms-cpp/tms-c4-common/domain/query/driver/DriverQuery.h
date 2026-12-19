#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4 team
 @Date: 2026/11/18
*/
#ifndef _DRIVER_QUERY_H_
#define _DRIVER_QUERY_H_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include <algorithm>

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

class DriverQuery : public PageQuery
{
    DTO_INIT(DriverQuery, PageQuery);

    DTO_FIELD(String, telephone);
    DTO_FIELD(String, driverName, "driverName");
    DTO_FIELD_INFO(driverName) {
        info->description = ZH_WORDS_GETTER("driver.field.driverName");
    }

public:
    std::string validate()
    {
        if (!pageIndex || pageIndex < 1)
            return "pageIndex invalidate.";
        if (!pageSize || pageSize < 1)
            return "pageSize invalidate.";
        // MySQL VARCHAR limits characters, while UTF-8 strings store bytes.
        if (driverName && std::count_if(driverName->begin(), driverName->end(),
            [](unsigned char ch) { return (ch & 0xC0) != 0x80; }) > 100)
            return "driverName invalidate.";
        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DRIVER_QUERY_H_
