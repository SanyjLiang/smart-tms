/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/29 21:50:00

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
#include "BracketService.h"
#include "dao/wan/BracketDAO.h"
#include "id/SnowFlake.h"
#include "SimpleDateTimeFormat.h"
#include <string>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <mutex>

namespace
{
	// 企业编号：AddDTO 不接收该字段，登录凭证里也没有（token 由外部服务用 RSA 私钥签发）。
	// 当前库中 t_oa_enterprise 只有主键为 1 的一条数据，故用常量占位。
	// 若企业主键不是 1，只改这一行即可。
	const int64_t DEFAULT_ENTERPRISE_ID = 1;

	// 审核状态：1 待审核（新增默认值）
	const int AUDIT_STATUS_PENDING = 1;
	// 删除状态：0 正常
	const int FLAG_NOT_DELETED = 0;
	// 创建人类型：企业端用户（若用户体系不同，只改这两行）
	const int CREATE_USER_TYPE_ENTERPRISE = 0;

	// 日期归一化：yyyy-MM-dd 补齐为 yyyy-MM-dd 00:00:00，否则 setDateTime 解析失败
	std::string normalizeDateTime(const std::string& value)
	{
		if (value.size() == 10) return value + " 00:00:00";
		return value;
	}

	// 从登录凭证解析用户ID，解析失败按 0 处理（表字段为 NOT NULL）
	int64_t parseUserId(const PayloadDTO& payload)
	{
		try
		{
			std::string id = payload.getId();
			return id.empty() ? 0 : std::stoll(id);
		}
		catch (const std::exception&)
		{
			return 0;
		}
	}

	// BracketDO stores decimal(9,2) columns as string; guard empty and invalid values
	double strToDouble(const std::string& value)
	{
		if (value.empty()) return 0.0;
		try { return std::stod(value); }
		catch (...) { return 0.0; }
	}

	// Format number to 2 decimals to match decimal(9,2) precision
	std::string toDecimalStr(double value)
	{
		std::ostringstream oss;
		oss << std::fixed << std::setprecision(2) << value;
		return oss.str();
	}

	// Local primary key generator for bracket.
	// lib-common SnowFlake uses high_resolution_clock, which maps to steady_clock
	// on MSVC (uptime only), so its timestamp goes negative and nextId() wraps
	// into a negative int64 that overflows the bigint unsigned column.
	// This generator uses system_clock instead and only affects bracket insert;
	// it can be removed once the shared library is fixed.
	int64_t nextBracketId()
	{
		static std::mutex idMtx;
		static uint64_t lastId = 0;
		std::lock_guard<std::mutex> lock(idMtx);
		auto ms = static_cast<uint64_t>(
			std::chrono::duration_cast<std::chrono::milliseconds>(
				std::chrono::system_clock::now().time_since_epoch()).count());
		// Keep the timestamp inside 51 bits so the result always stays positive
		uint64_t id = (ms << 12) & 0x7FFFFFFFFFFFFFFFULL;
		if (id <= lastId) id = lastId + 1;
		lastId = id;
		return static_cast<int64_t>(id);
	}
}

BracketDTO::Wrapper BracketService::getById(int64_t bracketId)
{
	// 查询数据
	BracketDAO dao;
	auto res = dao.selectById(bracketId, DEFAULT_ENTERPRISE_ID);

	// 没有查询到数据
	if (!res) return nullptr;

	// 查询到的数据转换成DTO（DTO 无 enterprise_id，不能出现在转换列表里）
	auto dto = BracketDTO::createShared();
	ZO_STAR_DOMAIN_DO_TO_DTO_1(dto, res,
		bracket_id, BracketId,
		business_mode, BusinessMode,
		bracket_no, BracketNo,
		shorthand_code, ShorthandCode,
		driving_license_pic, DrivingLicensePic,
		driving_license_ectype_pic, DrivingLicenseEctypePic,
		owner, Owner,
		nature, Nature,
		vin, Vin,
		type, Type,
		plate_color_code, PlateColorCode,
		register_time, RegisterTime,
		issue_time, IssueTime,
		manager_id, ManagerId,
		audit_status, AuditStatus);
	// decimal columns are string in BracketDO, convert back to number for DTO
	dto->tonnage = strToDouble(res->getTonnage());
	dto->weight = strToDouble(res->getWeight());
	return dto;
}

int64_t BracketService::saveData(const BracketAddDTO::Wrapper& dto, const PayloadDTO& payload)
{
	BracketDAO dao;
	std::string bracketNo = dto->bracket_no.getValue("");

	// 业务校验：同一企业下托架号不允许重复
	if (dao.existsBracketNo(DEFAULT_ENTERPRISE_ID, bracketNo, 0))

		return 0;

	// 封装DO对象（只搬非空字段，其余交给数据库默认值）
	BracketDO data;
	ZO_STAR_DOMAIN_DTO_TO_DO(data, dto,
		BusinessMode, business_mode,
		ShorthandCode, shorthand_code,
		BracketNo, bracket_no,
		Owner, owner,
		Nature, nature,
		Vin, vin,
		Type, type,
		PlateColorCode, plate_color_code,
		DrivingLicensePic, driving_license_pic,
		DrivingLicenseEctypePic, driving_license_ectype_pic);
	// decimal 字段在 BracketDO 中是字符串，DTO 传的是数字，这里按需转换
	if (dto->tonnage) data.setTonnage(toDecimalStr(dto->tonnage.getValue({})));
	if (dto->weight) data.setWeight(toDecimalStr(dto->weight.getValue({})));
	// 企业与主键：企业取常量，主键用雪花ID生成（表无自增）
	data.setEnterpriseId(DEFAULT_ENTERPRISE_ID);
	data.setBracketId(nextBracketId());
	// 日期字段归一化后再写入
	if (dto->register_time) data.setRegisterTime(normalizeDateTime(dto->register_time.getValue("")));
	if (dto->issue_time) data.setIssueTime(normalizeDateTime(dto->issue_time.getValue("")));
	// 新增数据默认待审核、未删除
	data.setAuditStatus(AUDIT_STATUS_PENDING);
	data.setDeletedFlag(FLAG_NOT_DELETED);
	// 创建人信息取自端点传入的登录凭证（拿不到时填 0 / 框架默认值，保持 NOT NULL 约束）
	data.setCreateUserId(parseUserId(payload));
	data.setCreateUserName(payload.getUsername());
	data.setCreateUserType(CREATE_USER_TYPE_ENTERPRISE);
	data.setCreateUserTypeDesc(ZH_WORDS_GETTER("bracket.create-user-type-desc"));
	std::string now = SimpleDateTimeFormat::format();
	data.setCreateTime(now);
	data.setUpdateTime(now);

	// 执行数据插入
	// 0: duplicated bracket_no, -1: insert failed
	return dao.insert(data) == 1 ? data.getBracketId() : -1;
}

bool BracketService::updateData(const BracketDTO::Wrapper& dto, const PayloadDTO& payload)
{
	BracketDAO dao;
	int64_t bracketId = dto->bracket_id.getValue(0);

	// 目标记录必须存在且未被删除
	auto existing = dao.selectById(bracketId, DEFAULT_ENTERPRISE_ID);
	if (!existing) return false;

	// 托架号发生变化时才校验唯一性
	if (dto->bracket_no)
	{
		std::string newNo = dto->bracket_no.getValue("");
		if (newNo != existing->getBracketNo() &&
			dao.existsBracketNo(existing->getEnterpriseId(), newNo, bracketId))
			return false;
	}

	// 封装DO对象
	BracketDO data;
	ZO_STAR_DOMAIN_DTO_TO_DO(data, dto,
		BusinessMode, business_mode,
		ShorthandCode, shorthand_code,
		BracketNo, bracket_no,
		Owner, owner,
		Nature, nature,
		Vin, vin,
		Type, type,
		PlateColorCode, plate_color_code,
		DrivingLicensePic, driving_license_pic,
		DrivingLicenseEctypePic, driving_license_ectype_pic);
	// decimal 字段在 BracketDO 中是字符串，DTO 传的是数字，这里按需转换
	if (dto->tonnage) data.setTonnage(toDecimalStr(dto->tonnage.getValue({})));
	if (dto->weight) data.setWeight(toDecimalStr(dto->weight.getValue({})));
	// 主键必填；update只更新非空字段，天然支持按需修改
	data.setBracketId(bracketId);
	// 日期字段归一化后再写入
	if (dto->register_time) data.setRegisterTime(normalizeDateTime(dto->register_time.getValue("")));
	if (dto->issue_time) data.setIssueTime(normalizeDateTime(dto->issue_time.getValue("")));
	// 更新人信息：解析不到用户时不覆盖原值
	int64_t userId = parseUserId(payload);
	if (userId > 0) data.setUpdateUserId(userId);
	std::string userName = payload.getUsername();
	if (!userName.empty()) data.setUpdateUserName(userName);
	// Any modification sends the bracket back to pending audit,
	// and clears the remark left by the previous review.
	data.setAuditStatus(AUDIT_STATUS_PENDING);
	data.setAuditRemark("");
	data.setUpdateTime(SimpleDateTimeFormat::format());

	// 执行数据修改
	// A zero row count means every submitted value equals the stored one (a valid no-op);
	// SQL failures are already logged inside SqlSession.
	dao.update(data);
	return true;
}
