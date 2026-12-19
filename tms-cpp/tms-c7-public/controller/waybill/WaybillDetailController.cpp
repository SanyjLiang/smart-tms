/*
 Copyright Zero One Star. All rights reserved.
 @Author: yeyushengfan
 @Date: 2026/11/20
 Licensed under the Apache License, Version 2.0 (the "License");
*/
#include "stdafx.h"
#include "WaybillDetailController.h"
#include <charconv>

namespace {
WaybillDetailJsonVO::Wrapper detailResponse(ResultStatus status, WaybillDetailDTO::Wrapper data = {})
{
    auto result = WaybillDetailJsonVO::createShared();
    result->init(data, status);
    return result;
}
}

void WaybillDetailController::addExamples(const std::shared_ptr<oatpp::web::server::api::Endpoint::Info>& info)
{
    auto data = WaybillDetailDTO::createShared();
    data->waybillId = 10001;
    data->waybillNumber = "WB-20261120-001";
    data->waybillStatus = 20;
    data->routeName = "Shanghai-Ningbo";
    data->leadSealNumber = "SEAL-20261120-001";
    data->driverName = "Sample Driver";
    data->vehicleNumber = "Sample Vehicle";

    auto& response = info->responses.at(Status::CODE_200);
    response.addExample("success", detailResponse(RS_SUCCESS, data));
    response.addExample("invalidParameters", detailResponse(RS_PARAMS_INVALID));
    response.addExample("notFound", detailResponse(RS_FAIL));
    response.addExample("serverError", detailResponse(RS_SERVER_ERROR));
    response.addExample("serviceUnavailable", detailResponse(RS_SERVER_BUSY));
}

WaybillDetailJsonVO::Wrapper WaybillDetailController::execQueryWaybillDetail(
    const QueryParams& params, const PayloadDTO& actor)
{
    const oatpp::data::share::StringKeyLabel key("waybillId");
    const auto value = params.get(key);
    if (!value || value->empty() || params.getAll().count(key) != 1) {
        return detailResponse(RS_PARAMS_INVALID);
    }

    v_int64 waybillId = 0;
    const char* end = value->data() + value->size();
    const auto parsed = std::from_chars(value->data(), end, waybillId);
    if (parsed.ec != std::errc{} || parsed.ptr != end || waybillId <= 0) {
        return detailResponse(RS_PARAMS_INVALID);
    }
    if (!service) {
        return detailResponse(RS_SERVER_BUSY);
    }

    try {
        auto detail = service->queryDetail(waybillId, actor);
        if (detail.status.getCode() != RS_SUCCESS.getCode()) {
            return detailResponse(detail.status);
        }
        if (!detail.data || !detail.data->waybillId || detail.data->waybillId != waybillId) {
            return detailResponse(RS_SERVER_ERROR);
        }
        return detailResponse(detail.status, detail.data);
    } catch (const std::exception&) {
        OATPP_LOGE("WaybillDetailController", "Waybill query failed");
        return detailResponse(RS_SERVER_ERROR);
    }
}
