#pragma once
#ifndef _CABINETQUERY_H_
#define _CABINETQUERY_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 柜型列表查询对象：对齐 c8 契约，该接口无查询参数
class CabinetQuery : public oatpp::DTO
{
    DTO_INIT(CabinetQuery, DTO);

public:
    // 数据校验：无参数，恒通过
    std::string validate()
    {
        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_CABINETQUERY_H_