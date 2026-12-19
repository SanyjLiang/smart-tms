#pragma once
#ifndef _CABINETTYPEOPTIONDTO_H_
#define _CABINETTYPEOPTIONDTO_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 柜型选项，类名与 c8 契约一致
class CabinetTypeOptionDTO : public oatpp::DTO
{
    DTO_INIT(CabinetTypeOptionDTO, DTO);

    // 柜型ID
    DTO_FIELD(Int64, cabinetId);
    DTO_FIELD_INFO(cabinetId) {
        info->description = ZH_WORDS_GETTER("cargo.field.cabinetId");
    }

    // 柜型名称
    DTO_FIELD(String, cabinetName);
    DTO_FIELD_INFO(cabinetName) {
        info->description = ZH_WORDS_GETTER("cargo.field.cabinetName");
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_CABINETTYPEOPTIONDTO_H_