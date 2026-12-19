#pragma once
#ifndef _BUSSINESSTYPEQUERY_H_
#define _BUSSINESSTYPEQUERY_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 业务类型列表查询对象：对齐 c8 契约，该接口无查询参数
class BussinessTypeQuery : public oatpp::DTO
{
    DTO_INIT(BussinessTypeQuery, DTO);

public:
    // 数据校验：无参数，恒通过
    std::string validate()
    {
        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_BUSSINESSTYPEQUERY_H_