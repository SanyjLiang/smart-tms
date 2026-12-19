#pragma once

#ifndef TRAILERDTO_H_
#define TRAILERDTO_H_

/*

挂车数据对象，列表里每一行的内容。

*/

#include"../../../GlobalInclude.h"
#include OATPP_CODEGEN_BEGIN(DTO)


class TrailerDTO:public oatpp::DTO{
    DTO_INIT(TrailerDTO, DTO);

    // 挂车编号
    API_DTO_FIELD_DEFAULT(String, id, ZH_WORDS_GETTER("trailer.field.id"));
    // 挂车名称
    API_DTO_FIELD_DEFAULT(String, trailerName, ZH_WORDS_GETTER("trailer.field.trailer-name"));
    // 挂车车牌号
    API_DTO_FIELD_DEFAULT(String, plateNo, ZH_WORDS_GETTER("trailer.field.plate-no"));
    // 挂车状态
    API_DTO_FIELD_DEFAULT(Int32, status, ZH_WORDS_GETTER("trailer.field.status"));
public:
    TrailerDTO()
    {
        id = "TR20261121001";
        trailerName = "trailer-01";
        plateNo = "FFF123456";
        status = 1; // 1 = 空闲
    }

};


#include OATPP_CODEGEN_END(DTO)
#endif //TRAILERDTO_H_