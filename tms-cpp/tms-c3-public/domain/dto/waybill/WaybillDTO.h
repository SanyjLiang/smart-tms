#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: silin
 @Date: 2026/11/19 21:05:00

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#ifndef _WAYBILL_DTO_
#define _WAYBILL_DTO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Waybill base data transfer object.
 * Field names are kept the same as the database columns so that the
 * domain model can be converted from/to the DO model automatically.
 */
class WaybillDTO : public oatpp::DTO
{
	DTO_INIT(WaybillDTO, DTO);

	// Waybill primary key
	DTO_FIELD(Int64, waybill_id) = 1001;
	DTO_FIELD_INFO(waybill_id) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybill_id");
	}

	// Waybill number
	DTO_FIELD(String, waybill_number) = "TYD2026102100004";
	DTO_FIELD_INFO(waybill_number) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybill_number");
	}

	// Waybill status: 10 waiting, 20 transporting, 30 finished, 50 canceled
	DTO_FIELD(Int32, waybill_status) = 20;
	DTO_FIELD_INFO(waybill_status) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybill_status");
	}

	// Waybill status description
	DTO_FIELD(String, waybill_status_name) = "transporting";
	DTO_FIELD_INFO(waybill_status_name) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybill_status_name");
	}

	// Order id which the waybill belongs to
	DTO_FIELD(Int64, order_id) = 2001;
	DTO_FIELD_INFO(order_id) {
		info->description = ZH_WORDS_GETTER("waybill.field.order_id");
	}

	// Order number
	DTO_FIELD(String, order_number) = "TDD2026102100004";
	DTO_FIELD_INFO(order_number) {
		info->description = ZH_WORDS_GETTER("waybill.field.order_number");
	}

	// Order type: 1 normal, 2 network, 3 unions
	DTO_FIELD(Int32, order_type) = 1;
	DTO_FIELD_INFO(order_type) {
		info->description = ZH_WORDS_GETTER("waybill.field.order_type");
	}

	// Text name of the order type, it is calculated from order_type
	DTO_FIELD(String, order_type_name) = "";
	DTO_FIELD_INFO(order_type_name) {
		info->description = ZH_WORDS_GETTER("waybill.field.order_type_name");
	}

	// Lead seal number
	DTO_FIELD(String, lead_seal_number) = "LS20261021001";
	DTO_FIELD_INFO(lead_seal_number) {
		info->description = ZH_WORDS_GETTER("waybill.field.lead_seal_number");
	}

	// Container number
	DTO_FIELD(String, container_number) = "CONT20261021001";
	DTO_FIELD_INFO(container_number) {
		info->description = ZH_WORDS_GETTER("waybill.field.container_number");
	}

	// Driver id
	DTO_FIELD(Int64, driver_id) = 3001;
	DTO_FIELD_INFO(driver_id) {
		info->description = ZH_WORDS_GETTER("waybill.field.driver_id");
	}

	// Driver name
	DTO_FIELD(String, driver_name) = "xiexun";
	DTO_FIELD_INFO(driver_name) {
		info->description = ZH_WORDS_GETTER("waybill.field.driver_name");
	}

	// Driver telephone
	DTO_FIELD(String, driver_telephone) = "13500000001";
	DTO_FIELD_INFO(driver_telephone) {
		info->description = ZH_WORDS_GETTER("waybill.field.driver_telephone");
	}

	// Vehicle id
	DTO_FIELD(Int64, vehicle_id) = 4001;
	DTO_FIELD_INFO(vehicle_id) {
		info->description = ZH_WORDS_GETTER("waybill.field.vehicle_id");
	}

	// Vehicle number
	DTO_FIELD(String, vehicle_number) = "chuanGS1023";
	DTO_FIELD_INFO(vehicle_number) {
		info->description = ZH_WORDS_GETTER("waybill.field.vehicle_number");
	}

	// Fleet id
	DTO_FIELD(Int64, fleet_id) = 5001;
	DTO_FIELD_INFO(fleet_id) {
		info->description = ZH_WORDS_GETTER("waybill.field.fleet_id");
	}

	// Fleet name
	DTO_FIELD(String, fleet_name) = "zero-one fleet";
	DTO_FIELD_INFO(fleet_name) {
		info->description = ZH_WORDS_GETTER("waybill.field.fleet_name");
	}

	// Receivable amount
	DTO_FIELD(Float64, receive_amount) = 700.0000;
	DTO_FIELD_INFO(receive_amount) {
		info->description = ZH_WORDS_GETTER("waybill.field.receive_amount");
	}

	// Payable amount
	DTO_FIELD(Float64, payable_amount) = 700.0000;
	DTO_FIELD_INFO(payable_amount) {
		info->description = ZH_WORDS_GETTER("waybill.field.payable_amount");
	}

	// Paid amount
	DTO_FIELD(Float64, paid_amount) = 0.0000;
	DTO_FIELD_INFO(paid_amount) {
		info->description = ZH_WORDS_GETTER("waybill.field.paid_amount");
	}

	// Loaded pound list quantity of the waybill
	DTO_FIELD(Float64, load_pound_list_quantity) = 33.000;
	DTO_FIELD_INFO(load_pound_list_quantity) {
		info->description = ZH_WORDS_GETTER("waybill.field.load_pound_list_quantity");
	}

	// Unloaded pound list quantity of the waybill
	DTO_FIELD(Float64, unload_pound_list_quantity) = 0.000;
	DTO_FIELD_INFO(unload_pound_list_quantity) {
		info->description = ZH_WORDS_GETTER("waybill.field.unload_pound_list_quantity");
	}

	// Signed pound list quantity of the waybill
	DTO_FIELD(Float64, sign_pound_list_quantity) = 0.000;
	DTO_FIELD_INFO(sign_pound_list_quantity) {
		info->description = ZH_WORDS_GETTER("waybill.field.sign_pound_list_quantity");
	}

	// Remark
	DTO_FIELD(String, remark) = "delivered on time";
	DTO_FIELD_INFO(remark) {
		info->description = ZH_WORDS_GETTER("waybill.field.remark");
	}

	// Load time
	DTO_FIELD(String, load_time) = "2026-10-22 08:10:00";
	DTO_FIELD_INFO(load_time) {
		info->description = ZH_WORDS_GETTER("waybill.field.load_time");
	}

	// Unload time
	DTO_FIELD(String, unload_time) = "2026-10-23 17:20:00";
	DTO_FIELD_INFO(unload_time) {
		info->description = ZH_WORDS_GETTER("waybill.field.unload_time");
	}

	// Create user name
	DTO_FIELD(String, create_user_name) = "nuo";
	DTO_FIELD_INFO(create_user_name) {
		info->description = ZH_WORDS_GETTER("waybill.field.create_user_name");
	}

	// Create time
	DTO_FIELD(String, create_time) = "2026-10-21 10:00:00";
	DTO_FIELD_INFO(create_time) {
		info->description = ZH_WORDS_GETTER("waybill.field.create_time");
	}
};

/**
 * Waybill goods data transfer object(rows of t_waybill_goods).
 */
class WaybillGoodsDTO : public oatpp::DTO
{
	DTO_INIT(WaybillGoodsDTO, DTO);

	// Goods record primary key
	DTO_FIELD(Int64, waybill_goods_id) = 8001;
	DTO_FIELD_INFO(waybill_goods_id) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybill_goods_id");
	}

	// Waybill id
	DTO_FIELD(Int64, waybill_id) = 1001;
	DTO_FIELD_INFO(waybill_id) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybill_id");
	}

	// Goods type
	DTO_FIELD(String, goods_type) = "steel";
	DTO_FIELD_INFO(goods_type) {
		info->description = ZH_WORDS_GETTER("waybill.field.goods_type");
	}

	// Goods name
	DTO_FIELD(String, goods_name) = "rebar";
	DTO_FIELD_INFO(goods_name) {
		info->description = ZH_WORDS_GETTER("waybill.field.goods_name");
	}

	// Goods quantity
	DTO_FIELD(Float64, goods_quantity) = 5.000;
	DTO_FIELD_INFO(goods_quantity) {
		info->description = ZH_WORDS_GETTER("waybill.field.goods_quantity");
	}

	// Goods unit: 1 ton, 2 piece, 3 cubic meter
	DTO_FIELD(Int32, goods_unit) = 1;
	DTO_FIELD_INFO(goods_unit) {
		info->description = ZH_WORDS_GETTER("waybill.field.goods_unit");
	}

	// Goods unit description
	DTO_FIELD(String, goods_unit_name) = "ton";
	DTO_FIELD_INFO(goods_unit_name) {
		info->description = ZH_WORDS_GETTER("waybill.field.goods_unit_name");
	}
};

/**
 * Waybill path data transfer object(rows of t_waybill_path).
 */
class WaybillPathDTO : public oatpp::DTO
{
	DTO_INIT(WaybillPathDTO, DTO);

	// Path record primary key
	DTO_FIELD(Int64, waybill_path_id) = 7001;
	DTO_FIELD_INFO(waybill_path_id) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybill_path_id");
	}

	// Waybill id (varchar in t_waybill_path)
	DTO_FIELD(String, waybill_id) = "1001";
	DTO_FIELD_INFO(waybill_id) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybill_id");
	}

	// Path type: 1 loading place, 2 unloading place
	DTO_FIELD(Int32, type) = 1;
	DTO_FIELD_INFO(type) {
		info->description = ZH_WORDS_GETTER("waybill.field.path_type");
	}

	// Province name
	DTO_FIELD(String, province_name) = "henan";
	DTO_FIELD_INFO(province_name) {
		info->description = ZH_WORDS_GETTER("waybill.field.province_name");
	}

	// City name
	DTO_FIELD(String, city_name) = "zhengzhou";
	DTO_FIELD_INFO(city_name) {
		info->description = ZH_WORDS_GETTER("waybill.field.city_name");
	}

	// District name
	DTO_FIELD(String, district_name) = "jinshui";
	DTO_FIELD_INFO(district_name) {
		info->description = ZH_WORDS_GETTER("waybill.field.district_name");
	}

	// Detail address
	DTO_FIELD(String, address) = "jinshui road 66";
	DTO_FIELD_INFO(address) {
		info->description = ZH_WORDS_GETTER("waybill.field.address");
	}

	// Contact name
	DTO_FIELD(String, contact_name) = "li si";
	DTO_FIELD_INFO(contact_name) {
		info->description = ZH_WORDS_GETTER("waybill.field.contact_name");
	}

	// Contact phone
	DTO_FIELD(String, contact_phone) = "13800000002";
	DTO_FIELD_INFO(contact_phone) {
		info->description = ZH_WORDS_GETTER("waybill.field.contact_phone");
	}

	// Longitude
	DTO_FIELD(Float64, longitude) = 113.625328;
	DTO_FIELD_INFO(longitude) {
		info->description = ZH_WORDS_GETTER("waybill.field.longitude");
	}

	// Latitude
	DTO_FIELD(Float64, latitude) = 34.746611;
	DTO_FIELD_INFO(latitude) {
		info->description = ZH_WORDS_GETTER("waybill.field.latitude");
	}
};

/**
 * Waybill loading/unloading voucher data transfer object(rows of t_waybill_voucher).
 * The attachment columns store comma separated file keys.
 */
class WaybillVoucherDTO : public oatpp::DTO
{
	DTO_INIT(WaybillVoucherDTO, DTO);

	// Voucher primary key
	DTO_FIELD(Int64, waybill_voucher_id) = 9001;
	DTO_FIELD_INFO(waybill_voucher_id) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybill_voucher_id");
	}

	// Waybill id
	DTO_FIELD(Int64, waybill_id) = 1001;
	DTO_FIELD_INFO(waybill_id) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybill_id");
	}

	// Voucher type: 1 loading, 2 unloading, 101 loading container, 102 unloading container
	DTO_FIELD(Int32, type) = 1;
	DTO_FIELD_INFO(type) {
		info->description = ZH_WORDS_GETTER("waybill.field.voucher_type");
	}

	// Voucher type description
	DTO_FIELD(String, type_name) = "loading";
	DTO_FIELD_INFO(type_name) {
		info->description = ZH_WORDS_GETTER("waybill.field.voucher_type_name");
	}

	// Voucher attachment file keys, separated by comma
	DTO_FIELD(String, attachment) = "file/2026/10/22/a.jpg,file/2026/10/22/b.jpg";
	DTO_FIELD_INFO(attachment) {
		info->description = ZH_WORDS_GETTER("waybill.field.attachment");
	}

	// Driver and vehicle photo file keys, separated by comma
	DTO_FIELD(String, scene_attachment) = "file/2026/10/22/c.jpg";
	DTO_FIELD_INFO(scene_attachment) {
		info->description = ZH_WORDS_GETTER("waybill.field.scene_attachment");
	}

	// Pound list attachment file keys, separated by comma
	DTO_FIELD(String, pound_list_attachment) = "";
	DTO_FIELD_INFO(pound_list_attachment) {
		info->description = ZH_WORDS_GETTER("waybill.field.pound_list_attachment");
	}

	// Voucher attachment count, calculated from attachment column
	DTO_FIELD(Int32, attachment_count) = 2;
	DTO_FIELD_INFO(attachment_count) {
		info->description = ZH_WORDS_GETTER("waybill.field.attachment_count");
	}

	// Driver and vehicle photo count, calculated from scene_attachment column
	DTO_FIELD(Int32, scene_attachment_count) = 1;
	DTO_FIELD_INFO(scene_attachment_count) {
		info->description = ZH_WORDS_GETTER("waybill.field.scene_attachment_count");
	}

	// Pound list attachment count, calculated from pound_list_attachment column
	DTO_FIELD(Int32, pound_list_attachment_count) = 0;
	DTO_FIELD_INFO(pound_list_attachment_count) {
		info->description = ZH_WORDS_GETTER("waybill.field.pound_list_attachment_count");
	}

	// Pound list quantity of this voucher record
	DTO_FIELD(Float64, pound_list_quantity) = 33.000;
	DTO_FIELD_INFO(pound_list_quantity) {
		info->description = ZH_WORDS_GETTER("waybill.field.pound_list_quantity");
	}

	// Location name
	DTO_FIELD(String, location) = "henan zhengzhou jinshui";
	DTO_FIELD_INFO(location) {
		info->description = ZH_WORDS_GETTER("waybill.field.location");
	}

	// Longitude
	DTO_FIELD(Float64, longitude) = 113.625328;
	DTO_FIELD_INFO(longitude) {
		info->description = ZH_WORDS_GETTER("waybill.field.longitude");
	}

	// Latitude
	DTO_FIELD(Float64, latitude) = 34.746611;
	DTO_FIELD_INFO(latitude) {
		info->description = ZH_WORDS_GETTER("waybill.field.latitude");
	}

	// Administrative area code
	DTO_FIELD(String, adcode) = "410105";
	DTO_FIELD_INFO(adcode) {
		info->description = ZH_WORDS_GETTER("waybill.field.adcode");
	}

	// Create user name
	DTO_FIELD(String, create_user_name) = "nuo";
	DTO_FIELD_INFO(create_user_name) {
		info->description = ZH_WORDS_GETTER("waybill.field.create_user_name");
	}

	// Create time
	DTO_FIELD(String, create_time) = "2026-10-22 08:10:00";
	DTO_FIELD_INFO(create_time) {
		info->description = ZH_WORDS_GETTER("waybill.field.create_time");
	}

	// Whether the voucher record can be edited (true when the waybill is not closed)
	DTO_FIELD(Boolean, can_edit) = true;
	DTO_FIELD_INFO(can_edit) {
		info->description = ZH_WORDS_GETTER("waybill.field.can_edit");
	}
};

/**
 * Paged voucher transfer object.
 */
class WaybillVoucherPageDTO : public PageDTO<WaybillVoucherDTO::Wrapper>
{
	DTO_INIT(WaybillVoucherPageDTO, PageDTO<WaybillVoucherDTO::Wrapper>);
};

/**
 * Add loading/unloading record request body.
 * Aligned with the c8 OpenAPI schema "AddLoadUnloadDTO": the field names are
 * camelCase because they are used as the JSON keys, and required means the
 * field is mandatory in the interface contract.
 */
class AddLoadUnloadDTO : public oatpp::DTO
{
	DTO_INIT(AddLoadUnloadDTO, DTO);

	// Waybill id
	API_DTO_FIELD_REQUIRE(UInt64, waybillId, "waybill id", true);
	// Voucher type: 1 loading, 2 unloading, 101 loading container, 102 unloading container
	API_DTO_FIELD_REQUIRE(Int32, type, "voucher type", true);
	// Voucher attachment file keys, separated by comma
	API_DTO_FIELD_REQUIRE(String, attachment, "voucher attachment", true);
	// Loading/unloading operation time, format yyyy-MM-dd HH:mm:ss
	API_DTO_FIELD_REQUIRE(String, operateTime, "operation time", true);
	// Driver and vehicle photo file keys, separated by comma
	API_DTO_FIELD_DEFAULT(String, sceneAttachment, "driver and vehicle photo");
	// Pound list attachment file keys, separated by comma
	API_DTO_FIELD_DEFAULT(String, poundListAttachment, "pound list attachment");
	// Loading/unloading place
	API_DTO_FIELD_DEFAULT(String, location, "location");
	// Longitude
	API_DTO_FIELD_DEFAULT(String, longitude, "longitude");
	// Latitude
	API_DTO_FIELD_DEFAULT(String, latitude, "latitude");
	// Pound weight
	API_DTO_FIELD_DEFAULT(Float64, poundWeight, "pound weight");
};

/**
 * Modify loading/unloading record request body.
 * Same fields as AddLoadUnloadDTO plus the voucher id which locates the record.
 */
class ModifyLoadUnloadDTO : public AddLoadUnloadDTO
{
	DTO_INIT(ModifyLoadUnloadDTO, AddLoadUnloadDTO);

	// Voucher id
	API_DTO_FIELD_REQUIRE(Int64, voucherId, "voucher id", true);
};

/**
 * Modify lead seal number request body.
 */
class ModifyLeadSealDTO : public oatpp::DTO
{
	DTO_INIT(ModifyLeadSealDTO, DTO);

	// Waybill id, used to locate the waybill to be modified
	API_DTO_FIELD_REQUIRE(UInt64, waybillId, "waybill id", true);
	// New lead seal number
	API_DTO_FIELD_REQUIRE(String, leadSealNumber, "lead seal number", true);
	// Lead seal number before the modification
	API_DTO_FIELD_DEFAULT(String, previousLeadSealNumber, "previous lead seal number");
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_WAYBILL_DTO_
