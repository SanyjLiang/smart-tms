/*
 Copyright Zero One Star. All rights reserved.

 @Author: dev
 @Date: 2026/11/23 15:00:00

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
#include "stdafx.h"
#include "ExportTrailerListController.h"
#include "service/yirihuaqi/ExportTrailerListService.h"
#include "ExcelComponent.h"
#include "SimpleDateTimeFormat.h"

/**
 * Remove the useless trailing zeros of a decimal text, such as 3.50 -> 3.5 and 3.00 -> 3.
 */
static std::string trimDecimal(const std::string& value)
{
	if (value.empty())
		return value;
	std::string text = value;
	size_t end = text.find_last_not_of('0');
	if (end != std::string::npos && text[end] == '.')
		end--;
	text.erase(end + 1);
	return text;
}

/**
 * Convert the audit status code into the display text.
 */
static std::string auditStatusText(int status)
{
	switch (status)
	{
	case 1:
		return ZH_WORDS_GETTER("export_trailer_list.text.auditStatus1");
	case 2:
		return ZH_WORDS_GETTER("export_trailer_list.text.auditStatus2");
	case 3:
		return ZH_WORDS_GETTER("export_trailer_list.text.auditStatus3");
	default:
		return "";
	}
}

std::shared_ptr<oatpp::web::server::api::ApiController::OutgoingResponse> ExportTrailerListController::execExportTrailerList(const ExportTrailerListQuery::Wrapper& query, const PayloadDTO& payload)
{
	// The caller must belong to an enterprise, otherwise the data scope cannot be limited
	const uint64_t enterpriseId = static_cast<uint64_t>(payload.getEnterpriseId());
	if (enterpriseId == 0)
	{
		auto denied = createResponse(Status::CODE_403, "{\"code\":403,\"message\":\"enterprise information is missing\"}");
		denied->putHeader(Header::CONTENT_TYPE, "application/json");
		return denied;
	}

	// Query the trailers of the enterprise which match the conditions
	auto rows = ExportTrailerListService().listAll(query, enterpriseId);

	// Write the data into the excel buffer
	auto buff = ExcelComponent().writeVectorToBuff("trailer",
		[rows](ExcelComponent* ex) {
			// Write the header
			ex->addHeader({
				ZH_WORDS_GETTER("export_trailer_list.field.index"),
				ZH_WORDS_GETTER("export_trailer_list.field.bracketNo"),
				ZH_WORDS_GETTER("export_trailer_list.field.type"),
				ZH_WORDS_GETTER("export_trailer_list.field.nature"),
				ZH_WORDS_GETTER("export_trailer_list.field.weight"),
				ZH_WORDS_GETTER("export_trailer_list.field.tonnage"),
				ZH_WORDS_GETTER("export_trailer_list.field.owner"),
				ZH_WORDS_GETTER("export_trailer_list.field.auditStatus"),
				ZH_WORDS_GETTER("export_trailer_list.field.createTime")
				});
			// Write the data
			int row = 2;
			int index = 1;
			for (auto item : rows)
			{
				int col = 1;
				ex->setCellValue(row, col++, std::to_string(index++));
				ex->setCellValue(row, col++, item->getBracketNo());
				ex->setCellValue(row, col++, item->getType());
				ex->setCellValue(row, col++, item->getNature());
				ex->setCellValue(row, col++, trimDecimal(item->getWeight()));
				ex->setCellValue(row, col++, trimDecimal(item->getTonnage()));
				ex->setCellValue(row, col++, item->getOwner());
				ex->setCellValue(row, col++, auditStatusText(item->getAuditStatus()));
				ex->setCellValue(row, col++, item->getCreateTime());
				ex->setRowProperties(row++);
			}
		});

	// Assemble the response data
	const char* charData = reinterpret_cast<const char*>(buff.data());
	auto fstring = String(charData, buff.size());

	// Create the response
	auto response = createResponse(Status::CODE_200, fstring);

	// Set the response headers
	std::string filename = "trailer-list-" + SimpleDateTimeFormat::format() + ".xlsx";
	response->putHeader("Content-Disposition", "attachment; filename=" + filename);
	response->putHeader(Header::CONTENT_TYPE, " application/vnd.openxmlformats-officedocument.spreadsheetml.sheet");

	// Return the result
	return response;
}
