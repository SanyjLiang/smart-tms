#pragma once

#ifndef WAYBILLLOADUNLOADDTO_H_
#define WAYBILLLOADUNLOADDTO_H_


#include"../../../GlobalInclude.h"


#include OATPP_CODEGEN_BEGIN(DTO)
/*

修改运单装/卸货的请求DTO

*/

class WaybillLoadUnloadDTO:public oatpp::DTO{

    DTO_INIT(WaybillLoadUnloadDTO,DTO);

    /*
     注意：API_DTO_FIELD 的最后一个参数是"字段初始值"，不是 Swagger 示例值。
     本接口是部分更新语义，未传的字段必须为空，否则会被默认值覆盖成脏数据，所以统一用 {} 初始化。
    */

    // 运单编号，必填
    API_DTO_FIELD(String, waybillId, ZH_WORDS_GETTER("waybill.field.id"), true, {});
    // 装货地址，选填
    API_DTO_FIELD(String, loadAddress, ZH_WORDS_GETTER("waybill.field.load-address"), false, {});
    // 装货时间，选填
    API_DTO_FIELD(String, loadTime, ZH_WORDS_GETTER("waybill.field.load-time"), false, {});
    // 卸货地址，选填
    API_DTO_FIELD(String, unloadAddress, ZH_WORDS_GETTER("waybill.field.unload-address"), false, {});
    // 卸货时间，选填
    API_DTO_FIELD(String, unloadTime, ZH_WORDS_GETTER("waybill.field.unloadTime"), false, {});
    // 货物数量（数值类型不能用 {} 初始化，会命中多个构造函数，用 nullptr）
    API_DTO_FIELD(UInt64, goodsNums, ZH_WORDS_GETTER("waybill.field.goods-nums"), false, nullptr);


};


#include OATPP_CODEGEN_END(DTO)


#endif //WAYBILLLOADUNLOADDTO_H_