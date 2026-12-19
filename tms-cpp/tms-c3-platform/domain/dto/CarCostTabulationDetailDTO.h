#pragma once
/*
 Copyright Zero One Star. All rights reserved.

DTO: car-cost tabulation detail.
Extends the list row with order/route/load-time/pay-mode/fuel-type fields.
Labels come from zh-dict.yaml; values are filled by the service layer.
*/
#ifndef _CAR_COST_TABULATION_DETAIL_DTO_
#define _CAR_COST_TABULATION_DETAIL_DTO_

#include "../../domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class CarCostTabulationDetailDTO : public oatpp::DTO
{
	DTO_INIT(CarCostTabulationDetailDTO, DTO);

	API_DTO_FIELD_DEFAULT(Int64, tabulationId, ZH_WORDS_GETTER("cost.fields.tabulationId"));
	API_DTO_FIELD_DEFAULT(Int64, moduleId, ZH_WORDS_GETTER("cost.fields.moduleId"));
	API_DTO_FIELD_DEFAULT(Int32, moduleType, ZH_WORDS_GETTER("cost.fields.moduleType"));
	API_DTO_FIELD_DEFAULT(Int64, waybillId, ZH_WORDS_GETTER("cost.fields.waybillId"));
	API_DTO_FIELD_DEFAULT(String, waybillNumber, ZH_WORDS_GETTER("cost.fields.waybillNumber"));
	API_DTO_FIELD_DEFAULT(String, orderNo, ZH_WORDS_GETTER("cost.fields.orderNo"));
	API_DTO_FIELD_DEFAULT(String, routeName, ZH_WORDS_GETTER("cost.fields.routeName"));
	API_DTO_FIELD_DEFAULT(String, containerNumber, ZH_WORDS_GETTER("cost.fields.containerNumber"));
	API_DTO_FIELD_DEFAULT(String, loadTime, ZH_WORDS_GETTER("cost.fields.loadTime"));
	API_DTO_FIELD_DEFAULT(String, businessDate, ZH_WORDS_GETTER("cost.fields.businessDate"));
	API_DTO_FIELD_DEFAULT(Int64, driverId, ZH_WORDS_GETTER("cost.fields.driverId"));
	API_DTO_FIELD_DEFAULT(String, driverName, ZH_WORDS_GETTER("cost.fields.driverName"));
	API_DTO_FIELD_DEFAULT(Int64, vehicleId, ZH_WORDS_GETTER("cost.fields.vehicleId"));
	API_DTO_FIELD_DEFAULT(String, vehicleNumber, ZH_WORDS_GETTER("cost.fields.vehicleNumber"));
	API_DTO_FIELD_DEFAULT(String, shortName, ZH_WORDS_GETTER("cost.fields.shortName"));
	API_DTO_FIELD_DEFAULT(Int64, categoryId, ZH_WORDS_GETTER("cost.fields.categoryId"));
	API_DTO_FIELD_DEFAULT(String, categoryName, ZH_WORDS_GETTER("cost.fields.categoryName"));
	API_DTO_FIELD_DEFAULT(Int32, costType, ZH_WORDS_GETTER("cost.fields.costType"));
	API_DTO_FIELD_DEFAULT(Int32, payMode, ZH_WORDS_GETTER("cost.fields.payMode"));
	API_DTO_FIELD_DEFAULT(Int64, oilCardId, ZH_WORDS_GETTER("cost.fields.oilCardId"));
	API_DTO_FIELD_DEFAULT(String, oilCardNo, ZH_WORDS_GETTER("cost.fields.oilCardNo"));
	API_DTO_FIELD_DEFAULT(Float64, oilConsumption, ZH_WORDS_GETTER("cost.fields.oilConsumption"));
	API_DTO_FIELD_DEFAULT(Int32, fuelType, ZH_WORDS_GETTER("cost.fields.fuelType"));
	API_DTO_FIELD_DEFAULT(Float64, amount, ZH_WORDS_GETTER("cost.fields.amount"));
	API_DTO_FIELD_DEFAULT(Int32, auditStatus, ZH_WORDS_GETTER("cost.fields.auditStatus"));
	API_DTO_FIELD_DEFAULT(String, auditRemark, ZH_WORDS_GETTER("cost.fields.auditRemark"));
	API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("cost.fields.remark"));
	API_DTO_FIELD_DEFAULT(String, attachment, ZH_WORDS_GETTER("cost.fields.attachment"));
	API_DTO_FIELD_DEFAULT(String, createTime, ZH_WORDS_GETTER("cost.fields.createTime"));

public:
	// Zero values only: real data is filled by the service layer, so a NULL
	// column must stay blank instead of showing a leftover sample value.
	CarCostTabulationDetailDTO()
	{
		tabulationId = v_int64(0);
		moduleId = v_int64(0);
		moduleType = 0;
		waybillId = v_int64(0);
		waybillNumber = "";
		orderNo = "";
		routeName = "";
		containerNumber = "";
		loadTime = "";
		businessDate = "";
		driverId = v_int64(0);
		driverName = "";
		vehicleId = v_int64(0);
		vehicleNumber = "";
		shortName = "";
		categoryId = v_int64(0);
		categoryName = "";
		costType = 0;
		payMode = 0;
		oilCardId = v_int64(0);
		oilCardNo = "";
		oilConsumption = v_float64(0);
		fuelType = 0;
		amount = v_float64(0);
		auditStatus = 0;
		auditRemark = "";
		remark = "";
		attachment = "";
		createTime = "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_CAR_COST_TABULATION_DETAIL_DTO_
