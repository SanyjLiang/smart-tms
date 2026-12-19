#pragma once
/*
 Copyright Zero One Star. All rights reserved.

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
#ifndef _WAY_BILL_DTO_H_
#define _WAY_BILL_DTO_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Waybill detail returned to the order detail page.
 */
class GetWaybillDetailDTO : public oatpp::DTO {
	DTO_INIT(GetWaybillDetailDTO, DTO)

	// Waybill id
	API_DTO_FIELD_DEFAULT(Int64, waybillId, ZH_WORDS_GETTER("waybill.field.waybillId"));
	// Order id
	API_DTO_FIELD_DEFAULT(Int64, orderId, ZH_WORDS_GETTER("waybill.field.orderId"));
	// Shipper short name
	API_DTO_FIELD_DEFAULT(String, shipperName, ZH_WORDS_GETTER("waybill.field.shipperName"));
	// Business date
	API_DTO_FIELD_DEFAULT(String, businessTime, ZH_WORDS_GETTER("waybill.field.businessTime"));
	// Settlement mode, the code stored in t_waybill.settle_mode
	API_DTO_FIELD_DEFAULT(Int32, settlementMethod, ZH_WORDS_GETTER("waybill.field.settlementMethod"));
	// Settlement type, the code stored in t_waybill.settle_type
	API_DTO_FIELD_DEFAULT(Int32, settlementType, ZH_WORDS_GETTER("waybill.field.settlementType"));
	// Driver name
	API_DTO_FIELD_DEFAULT(String, driverName, ZH_WORDS_GETTER("waybill.field.driverName"));
	// Vehicle plate number
	API_DTO_FIELD_DEFAULT(String, vehicleNo, ZH_WORDS_GETTER("waybill.field.vehicleNo"));
	// Audit status
	API_DTO_FIELD_DEFAULT(Int32, auditStatus, ZH_WORDS_GETTER("waybill.field.auditStatus"));
	// Waybill status
	API_DTO_FIELD_DEFAULT(Int32, waybillStatus, ZH_WORDS_GETTER("waybill.field.waybillStatus"));
	// Loading place
	API_DTO_FIELD_DEFAULT(String, loadingPlace, ZH_WORDS_GETTER("waybill.field.loadingPlace"));
	// Unloading place
	API_DTO_FIELD_DEFAULT(String, unloadingPlace, ZH_WORDS_GETTER("waybill.field.unloadingPlace"));
	// Receivable amount of the waybill
	API_DTO_FIELD_DEFAULT(String, waybillAmount, ZH_WORDS_GETTER("waybill.field.waybillAmount"));
	// Create user
	API_DTO_FIELD_DEFAULT(String, createUser, ZH_WORDS_GETTER("waybill.field.createUser"));
	// Dispatcher, t_waybill has no such column yet, kept empty for the front end
	API_DTO_FIELD_DEFAULT(String, dispatcher, ZH_WORDS_GETTER("waybill.field.dispatcher"));
	// Create time
	API_DTO_FIELD_DEFAULT(String, createTime, ZH_WORDS_GETTER("waybill.field.createTime"));
};

/**
 * One loading/unloading record of a waybill.
 */
class GetLoadingUnloadingListDTO : public oatpp::DTO {
	DTO_INIT(GetLoadingUnloadingListDTO, DTO);

	// Record id, t_waybill_path.waybill_path_id
	API_DTO_FIELD_DEFAULT(Int64, loadingunloadingId, ZH_WORDS_GETTER("waybill.field.loadingunloadingId"));
	// Node type, 1 means loading, 2 means unloading
	API_DTO_FIELD_DEFAULT(Int32, type, ZH_WORDS_GETTER("waybill.field.pathType"));
	// Address of the node
	API_DTO_FIELD_DEFAULT(String, address, ZH_WORDS_GETTER("waybill.field.address"));
	// Contact name
	API_DTO_FIELD_DEFAULT(String, contactName, ZH_WORDS_GETTER("waybill.field.contactName"));
	// Contact phone
	API_DTO_FIELD_DEFAULT(String, contactPhone, ZH_WORDS_GETTER("waybill.field.contactPhone"));
	// Last update time
	API_DTO_FIELD_DEFAULT(String, updateTime, ZH_WORDS_GETTER("waybill.field.updateTime"));
};

#endif // !_WAY_BILL_DTO_H_