#include "stdafx.h"
#include "CommonController.h"
#include "../../service/feng/WaybillVoucherService.h"
#include "../../domain/dto/CommonDTO.h"  // 换回CommonDTO.h

LoadingListJsonVO::Wrapper CommonController::execqueryLoadinglist(const Int64& waybill_id) {
    auto jvo = LoadingListJsonVO::createShared();
    if (!waybill_id)
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }
    auto dataList = WaybillVoucherService().getListByWaybillId(waybill_id.getValue({}));
    jvo->success(dataList);
    return jvo;
}

LoadingJsonVO::Wrapper CommonController::execqueryLoading(const Int64& waybill_id) {
    auto jvo = LoadingJsonVO::createShared();
    if (!waybill_id)
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }
    auto data = WaybillVoucherService().getByWaybillId(waybill_id.getValue({}));
    jvo->success(data);
    return jvo;
}

Int64JsonVO::Wrapper CommonController::execAddloading(const ADD_loadingDTO::Wrapper& dto) {
    auto jvo = Int64JsonVO::createShared();

    // ========== 手写校验逻辑，替代原来的 dto->validate() ==========
    std::string errMsg;
    if (!dto->waybill_id)
    {
        errMsg = "运单号不能为空";
    }
    else if (!dto->type)
    {
        errMsg = "装卸类型不能为空";
    }
    else if (dto->type != 1 && dto->type != 2)
    {
        errMsg = "装卸类型只能是1(装货)或者2(卸货)";
    }
    else if (dto->type == 1)
    {
        if (!dto->load_pound_list_quantity || *dto->load_pound_list_quantity < 0.01 || *dto->load_pound_list_quantity > 999999.0)
        {
            errMsg = "装货磅重范围必须在0.01 ~ 999999之间";
        }
        if (!dto->load_time || dto->load_time->empty())
        {
            errMsg = "装货类型时，load_time不能为空";
        }
    }
    else if (dto->type == 2)
    {
        if (!dto->unload_pound_list_quantity || *dto->unload_pound_list_quantity < 0.01 || *dto->unload_pound_list_quantity > 999999.0)
        {
            errMsg = "卸货磅重范围必须在0.01 ~ 999999之间";
        }
        if (!dto->unload_time || dto->unload_time->empty())
        {
            errMsg = "卸货类型时，unload_time不能为空";
        }
    }
    if (dto->latitude)
    {
        if (*dto->latitude < -90.0 || *dto->latitude > 90.0)
        {
            errMsg = "纬度范围必须在 -90 ~ 90 之间";
        }
    }
    if (dto->longitude)
    {
        if (*dto->longitude < -180.0 || *dto->longitude > 180.0)
        {
            errMsg = "经度范围必须在 -180 ~ 180 之间";
        }
    }
    // ==========================================================

    if (!errMsg.empty())
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }

    WaybillVoucherService service;
    bool res = service.saveData(dto);
    if (res)
    {
        jvo->success(res);
    }
    else
    {
        jvo->fail(res);
    }
    return jvo;
}
