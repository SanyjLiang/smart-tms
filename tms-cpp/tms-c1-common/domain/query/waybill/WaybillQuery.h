#pragma once

#ifndef _WAYBILL_QUERY_
#define _WAYBILL_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// Query object of the load / unload record detail, the voucher id identifies one record
class GoodsHandleRecordDetailQuery : public oatpp::DTO
{
	DTO_INIT(GoodsHandleRecordDetailQuery, DTO);
	// Load / unload voucher id, required
	API_DTO_FIELD_REQUIRE(UInt64, voucherId, ZH_WORDS_GETTER("waybill.field.voucherId"), true);

public:
	// Return an empty string when the query is valid, otherwise the error message
	std::string validate() const
	{
		if (!voucherId || voucherId.getValue(0) == 0)
		{
			return "voucherId is required and must be a positive integer";
		}
		return "";
	}
};

// Query object of the load / unload record list
class GoodsHandleRecordListQuery : public oatpp::DTO
{
	DTO_INIT(GoodsHandleRecordListQuery, DTO);
	// Waybill id, required
	API_DTO_FIELD_REQUIRE(UInt64, waybillId, ZH_WORDS_GETTER("waybill.field.waybillId"), true);
	// Load / unload type, 1 load and 2 unload, optional filter
	API_DTO_FIELD_REQUIRE(Int32, type, ZH_WORDS_GETTER("waybill.field.type"), false);

public:
	// Return an empty string when the query is valid, otherwise the error message
	std::string validate() const
	{
		if (!waybillId || waybillId.getValue(0) == 0)
		{
			return "waybillId is required and must be a positive integer";
		}
		return "";
	}
};

// Query object of the waybill detail
class WaybillQuery : public oatpp::DTO
{
	DTO_INIT(WaybillQuery, DTO);
	// Waybill id, required
	API_DTO_FIELD_REQUIRE(UInt64, waybillId, ZH_WORDS_GETTER("waybill.detail.waybillId"), true);

public:
	// Return an empty string when the query is valid, otherwise the error message
	std::string validate() const
	{
		if (!waybillId || waybillId.getValue(0) == 0)
		{
			return "waybillId is required and must be a positive integer";
		}
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_WAYBILL_QUERY_
