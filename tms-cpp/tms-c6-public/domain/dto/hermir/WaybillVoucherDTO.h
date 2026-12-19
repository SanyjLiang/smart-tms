#pragma once

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class WaybillVoucherDTO : public oatpp::DTO
{
	DTO_INIT(WaybillVoucherDTO, DTO);

	DTO_FIELD(Int64, waybillVoucherId, "waybill_voucher_id") = 9001;
	DTO_FIELD_INFO(waybillVoucherId) { info->description = ZH_WORDS_GETTER("waybill-voucher.fields.id"); }
	DTO_FIELD(Int64, waybillId, "waybill_id") = 1001;
	DTO_FIELD_INFO(waybillId) { info->description = ZH_WORDS_GETTER("waybill-voucher.fields.waybill-id"); }
	DTO_FIELD(Int32, type) = 1;
	DTO_FIELD_INFO(type) { info->description = ZH_WORDS_GETTER("waybill-voucher.fields.type"); }
	DTO_FIELD(String, attachment) = "voucher/load-9001.jpg";
	DTO_FIELD_INFO(attachment) { info->description = ZH_WORDS_GETTER("waybill-voucher.fields.attachment"); }
	DTO_FIELD(String, sceneAttachment, "scene_attachment") = "voucher/scene-9001.jpg";
	DTO_FIELD_INFO(sceneAttachment) { info->description = ZH_WORDS_GETTER("waybill-voucher.fields.scene-attachment"); }
	DTO_FIELD(String, poundListAttachment, "pound_list_attachment") = "voucher/weight-9001.jpg";
	DTO_FIELD_INFO(poundListAttachment) { info->description = ZH_WORDS_GETTER("waybill-voucher.fields.pound-list-attachment"); }
	DTO_FIELD(String, location) = ZH_WORDS_GETTER("waybill-voucher.samples.location");
	DTO_FIELD_INFO(location) { info->description = ZH_WORDS_GETTER("waybill-voucher.fields.location"); }
	DTO_FIELD(Float64, longitude) = 113.625328;
	DTO_FIELD_INFO(longitude) { info->description = ZH_WORDS_GETTER("waybill-voucher.fields.longitude"); }
	DTO_FIELD(Float64, latitude) = 34.746611;
	DTO_FIELD_INFO(latitude) { info->description = ZH_WORDS_GETTER("waybill-voucher.fields.latitude"); }
	DTO_FIELD(Float64, poundListQuantity, "pound_list_quantity") = 18.5;
	DTO_FIELD_INFO(poundListQuantity) { info->description = ZH_WORDS_GETTER("waybill-voucher.fields.pound-list-quantity"); }
	DTO_FIELD(String, createTime, "create_time") = "2026-11-19 08:30:00";
	DTO_FIELD_INFO(createTime) { info->description = ZH_WORDS_GETTER("waybill-voucher.fields.create-time"); }
};

#include OATPP_CODEGEN_END(DTO)
