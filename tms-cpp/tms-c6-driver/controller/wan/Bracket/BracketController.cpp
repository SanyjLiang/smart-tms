/*
@Author: wan
@Date : 2026 / 11 / 29 20 : 30 : 00

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

https ://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
*/
#include "stdafx.h"
#include "BracketController.h"
#include "service/wan/BracketService.h"
#include "oatpp/core/base/Environment.hpp"
#include <cctype>
#include <string>

namespace
{
	// 托架号最大长度，与表字段 varchar(200) 对齐
	const size_t MAX_BRACKET_NO_LEN = 200;
	// 速记码最大长度
	const size_t MAX_SHORTHAND_CODE_LEN = 200;

	// 判断字符串是否为空，nullptr 与空串都算空
	bool isBlank(const oatpp::String& value)
	{
		if (!value) return true;
		return value.getValue("").empty();
	}

	// 校验日期时间格式：只允许 yyyy-MM-dd 或 yyyy-MM-dd HH:mm:ss
	bool isValidDateTime(const oatpp::String& value)
	{
		// 未传值视为合法，可空字段交给数据库
		if (!value) return true;
		std::string text = value.getValue("");
		if (text.size() != 10 && text.size() != 19) return false;
		for (size_t i = 0; i < text.size(); ++i)
		{
			char c = text[i];
			if (i == 4 || i == 7) { if (c != '-') return false; continue; }
			if (i == 10) { if (c != ' ') return false; continue; }
			if (i == 13 || i == 16) { if (c != ':') return false; continue; }
			if (std::isdigit(static_cast<unsigned char>(c)) == 0) return false;
		}
		// 月份、日期取值范围校验
		int month = std::stoi(text.substr(5, 2));
		int day = std::stoi(text.substr(8, 2));
		return month >= 1 && month <= 12 && day >= 1 && day <= 31;
	}

	// 校验新增参数，返回空串表示通过
	std::string checkAddDTO(const BracketAddDTO::Wrapper& dto)
	{
		if (!dto) return ZH_WORDS_GETTER("bracket.error.params-empty");
		if (!dto->business_mode) return ZH_WORDS_GETTER("bracket.error.business-mode-required");
		if (isBlank(dto->bracket_no)) return ZH_WORDS_GETTER("bracket.error.bracket-no-required");
		if (dto->bracket_no.getValue("").size() > MAX_BRACKET_NO_LEN) return ZH_WORDS_GETTER("bracket.error.bracket-no-too-long");
		if (isBlank(dto->shorthand_code)) return ZH_WORDS_GETTER("bracket.error.shorthand-code-required");
		if (dto->shorthand_code.getValue("").size() > MAX_SHORTHAND_CODE_LEN) return ZH_WORDS_GETTER("bracket.error.shorthand-code-too-long");
		if (dto->weight && dto->weight.getValue(0) < 0) return ZH_WORDS_GETTER("bracket.error.weight-negative");
		if (dto->tonnage && dto->tonnage.getValue(0) < 0) return ZH_WORDS_GETTER("bracket.error.tonnage-negative");
		if (!isValidDateTime(dto->register_time)) return ZH_WORDS_GETTER("bracket.error.register-time-format");
		if (!isValidDateTime(dto->issue_time)) return ZH_WORDS_GETTER("bracket.error.issue-time-format");
		return "";
	}

	// 校验修改参数：字段可空，但传值时必须合法
	std::string checkModifyDTO(const BracketDTO::Wrapper& dto)
	{
		if (!dto) return ZH_WORDS_GETTER("bracket.error.params-empty");
		if (!dto->bracket_id || dto->bracket_id.getValue(0) <= 0) return ZH_WORDS_GETTER("bracket.error.bracket-id-required");
		if (dto->bracket_no && isBlank(dto->bracket_no)) return ZH_WORDS_GETTER("bracket.error.bracket-no-required");
		if (dto->bracket_no && dto->bracket_no.getValue("").size() > MAX_BRACKET_NO_LEN) return ZH_WORDS_GETTER("bracket.error.bracket-no-too-long");
		if (dto->shorthand_code && dto->shorthand_code.getValue("").size() > MAX_SHORTHAND_CODE_LEN) return ZH_WORDS_GETTER("bracket.error.shorthand-code-too-long");
		if (dto->weight && dto->weight.getValue(0) < 0) return ZH_WORDS_GETTER("bracket.error.weight-negative");
		if (dto->tonnage && dto->tonnage.getValue(0) < 0) return ZH_WORDS_GETTER("bracket.error.tonnage-negative");
		if (!isValidDateTime(dto->register_time)) return ZH_WORDS_GETTER("bracket.error.register-time-invalid");
		if (!isValidDateTime(dto->issue_time)) return ZH_WORDS_GETTER("bracket.error.issue-time-invalid");
		return "";
	}
}

// 查询详情
BracketJsonVO::Wrapper BracketController::executeQueryOne(const Int64& bracketId)
{
	auto jvo = BracketJsonVO::createShared();
	// 参数校验：主键必须为正整数
	if (!bracketId || bracketId.getValue(0) <= 0)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}
	try
	{
		auto dto = BracketService().getById(bracketId.getValue(0));
		// 记录不存在或已软删
		if (!dto)
		{
			jvo->init(nullptr, RS_FAIL);
			return jvo;
		}
		jvo->success(dto);
	}
	catch (const std::exception& e)
	{
		OATPP_LOGE("BracketController", "query one bracket failed: %s", e.what());
		jvo->init(nullptr, RS_SERVER_ERROR);
	}
	return jvo;
}

// 新增挂车
NoDataJsonVO::Wrapper BracketController::executeAdd(const BracketAddDTO::Wrapper& dto, const PayloadDTO& payload)
{
	auto jvo = NoDataJsonVO::createShared();
	// 参数校验
	std::string errmsg = checkAddDTO(dto);
	if (!errmsg.empty())
	{
		jvo->init(ResultStatus(errmsg, RS_PARAMS_INVALID.getCode()));
		return jvo;
	}
	try
	{
		int64_t id = BracketService().saveData(dto, payload);
		// 0 means duplicated bracket_no, -1 means the insert failed
		if (id == 0)
		{
			jvo->init(ResultStatus(ZH_WORDS_GETTER("bracket.error.bracket-no-duplicated"), RS_FAIL.getCode()));
			return jvo;
		}
		if (id < 0)
		{
			jvo->init(ResultStatus(ZH_WORDS_GETTER("bracket.error.save-failed"), RS_FAIL.getCode()));
			return jvo;
		}
		jvo->init(RS_SUCCESS);
	}
	catch (const std::exception& e)
	{
		OATPP_LOGE("BracketController", "add bracket failed: %s", e.what());
		jvo->init(RS_SERVER_ERROR);
	}
	return jvo;
}

// 修改挂车
NoDataJsonVO::Wrapper BracketController::executeModify(const BracketDTO::Wrapper& dto, const PayloadDTO& payload)
{
	auto jvo = NoDataJsonVO::createShared();
	// 参数校验
	std::string errmsg = checkModifyDTO(dto);
	if (!errmsg.empty())
	{
		jvo->init(ResultStatus(errmsg, RS_PARAMS_INVALID.getCode()));
		return jvo;
	}
	try
	{
		// 返回 false 表示记录不存在 / 已删除 / 托架号与其他记录冲突
		if (!BracketService().updateData(dto, payload))
		{
			jvo->init(ResultStatus(ZH_WORDS_GETTER("bracket.error.bracket-no-conflict"), RS_FAIL.getCode()));
			return jvo;
		}
		jvo->init(RS_SUCCESS);
	}
	catch (const std::exception& e)
	{
		OATPP_LOGE("BracketController", "modify bracket failed: %s", e.what());
		jvo->init(RS_SERVER_ERROR);
	}
	return jvo;
}
