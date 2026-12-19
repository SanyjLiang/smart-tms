/*
 完成者：George
 模块：tms-c4-common
 说明：接口文档阶段，只定义接口与数据结构，不实现 service / dao
*/
#pragma once

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 修改装卸货入参
class WaybillLoadDTO : public oatpp::DTO
{
	DTO_INIT(WaybillLoadDTO, oatpp::DTO);

	// 运单ID
	API_DTO_FIELD(oatpp::Int64, waybillId, ZH_WORDS_GETTER("waybill-load.field.waybill-id"), true, 1001);

	// 装卸货类型：1 装货，2 卸货
	API_DTO_FIELD(oatpp::Int8, type, ZH_WORDS_GETTER("waybill-load.field.type"), true, 1);

	// 凭证图片地址
	API_DTO_FIELD(oatpp::String, attachment, ZH_WORDS_GETTER("waybill-load.field.attachment"), true, "voucher-20261122.png");

	// 人车合影地址
	API_DTO_FIELD(oatpp::String, sceneAttachment, ZH_WORDS_GETTER("waybill-load.field.scene-attachment"), false, "scene-20261122.png");

	// 磅单图片地址
	API_DTO_FIELD(oatpp::String, poundListAttachment, ZH_WORDS_GETTER("waybill-load.field.pound-list-attachment"), false, "pound-20261122.png");

	// 磅重
	API_DTO_FIELD(oatpp::Float64, poundQuantity, ZH_WORDS_GETTER("waybill-load.field.pound-quantity"), false, 12.5);

	// 位置
	API_DTO_FIELD(oatpp::String, location, ZH_WORDS_GETTER("waybill-load.field.location"), false, "Hangzhou Yuhang WenYi West Road");

	// 纬度
	API_DTO_FIELD(oatpp::Float64, latitude, ZH_WORDS_GETTER("waybill-load.field.latitude"), false, 30.28);

	// 经度
	API_DTO_FIELD(oatpp::Float64, longitude, ZH_WORDS_GETTER("waybill-load.field.longitude"), false, 120.01);

	// 装卸货实际发生时间（时间戳，秒）
	API_DTO_FIELD(oatpp::Int64, loadTime, ZH_WORDS_GETTER("waybill-load.field.load-time"), true, 1763712000);
public:
	/**
	 * Validate the request payload.
	 * @return empty string when valid, otherwise the error message
	 */
	std::string validate() const
	{
		if (!waybillId || *waybillId <= 0)
			return "waybillId must be a positive number";
		if (!type || (*type != 1 && *type != 2))
			return "type must be 1 (loading) or 2 (unloading)";
		if (!attachment || attachment->empty())
			return "attachment must not be empty";
		if (attachment->size() > 2000)
			return "attachment must not exceed 2000 characters";
		if (poundQuantity && *poundQuantity < 0)
			return "poundQuantity must not be negative";
		if (latitude && (*latitude < -90 || *latitude > 90))
			return "latitude must be between -90 and 90";
		if (longitude && (*longitude < -180 || *longitude > 180))
			return "longitude must be between -180 and 180";
		if (!loadTime || *loadTime <= 0)
			return "loadTime must be a positive timestamp";
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)