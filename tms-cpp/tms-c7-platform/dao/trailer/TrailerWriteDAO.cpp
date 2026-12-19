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
#include "stdafx.h"
#include "TrailerWriteDAO.h"
#include "TrailerSql.h"
#include <stdexcept>

namespace {
template<class T>
void appendRequired(SqlParams& params, const char* type, const std::shared_ptr<T>& value, const char* column)
{
    if (!value)
    {
        throw std::invalid_argument(std::string("Missing trailer field: ") + column);
    }
    params.emplace_back(type, value);
}

template<class T>
void appendNullable(SqlParams& params, const char* type, const std::shared_ptr<T>& value)
{
    if (value)
    {
        params.emplace_back(type, value);
    }
    else
    {
        SQLPARAMS_PUSH(params, "nul", int, sql::DataType::SQLNULL);
    }
}

SqlParams makeFormParams(const TrailerWriteDO& trailer)
{
    SqlParams params;
    appendNullable(params, "s", trailer.getShorthandCodePtr());
    appendRequired(params, "i", trailer.getBusinessModePtr(), "business_mode");
    appendRequired(params, "s", trailer.getBracketNoPtr(), "bracket_no");
    appendNullable(params, "ll", trailer.getManagerIdPtr());
    appendNullable(params, "s", trailer.getOwnerPtr());
    appendNullable(params, "s", trailer.getNaturePtr());
    appendNullable(params, "s", trailer.getVinPtr());
    appendNullable(params, "s", trailer.getTypePtr());
    appendNullable(params, "i", trailer.getPlateColorCodePtr());
    appendNullable(params, "s", trailer.getWeightPtr());
    appendNullable(params, "s", trailer.getTonnagePtr());
    appendNullable(params, "s", trailer.getRegisterTimePtr());
    appendNullable(params, "s", trailer.getIssueTimePtr());
    appendNullable(params, "s", trailer.getDrivingLicenseAttachmentPtr());
    appendNullable(params, "s", trailer.getDrivingLicenseEctypeAttachmentPtr());
    return params;
}
}

uint64_t TrailerWriteDAO::allocateId()
{
    return selection_sql::count(sqlSession, "SELECT UUID_SHORT()", SqlParams{});
}

bool TrailerWriteDAO::existsById(int64_t enterpriseId, int64_t bracketId)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "ll", int64_t, bracketId);
    SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
    return selection_sql::count(sqlSession,
        "SELECT EXISTS(SELECT 1 FROM t_bracket WHERE bracket_id = ? AND enterprise_id = ? AND deleted_flag = 0)",
        params) != 0;
}

int TrailerWriteDAO::insertTrailer(const TrailerWriteDO& trailer)
{
    auto params = makeFormParams(trailer);
    appendRequired(params, "ll", trailer.getBracketIdPtr(), "bracket_id");
    appendRequired(params, "ll", trailer.getEnterpriseIdPtr(), "enterprise_id");
    appendRequired(params, "ll", trailer.getCreateUserIdPtr(), "create_user_id");
    appendRequired(params, "s", trailer.getCreateUserNamePtr(), "create_user_name");
    appendRequired(params, "i", trailer.getCreateUserTypePtr(), "create_user_type");
    appendRequired(params, "s", trailer.getCreateUserTypeDescPtr(), "create_user_type_desc");
    return selection_sql::update(sqlSession,
        "INSERT INTO t_bracket (shorthand_code, business_mode, bracket_no, manager_id, owner, nature, "
        "vin, type, plate_color_code, weight, tonnage, register_time, issue_time, "
        "driving_license_attachment, driving_license_ectype_attachment, bracket_id, enterprise_id, "
        "create_user_id, create_user_name, create_user_type, create_user_type_desc, audit_status, deleted_flag) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, 1, 0)", params);
}

int TrailerWriteDAO::updateTrailer(const TrailerWriteDO& trailer)
{
    auto params = makeFormParams(trailer);
    appendNullable(params, "ll", trailer.getUpdateUserIdPtr());
    appendNullable(params, "s", trailer.getUpdateUserNamePtr());
    appendRequired(params, "ll", trailer.getBracketIdPtr(), "bracket_id");
    appendRequired(params, "ll", trailer.getEnterpriseIdPtr(), "enterprise_id");
    return selection_sql::update(sqlSession,
        "UPDATE t_bracket SET shorthand_code = ?, business_mode = ?, bracket_no = ?, manager_id = ?, "
        "owner = ?, nature = ?, vin = ?, type = ?, plate_color_code = ?, weight = ?, tonnage = ?, "
        "register_time = ?, issue_time = ?, driving_license_attachment = ?, driving_license_ectype_attachment = ?, "
        "update_user_id = ?, update_user_name = ?, update_time = CURRENT_TIMESTAMP "
        "WHERE bracket_id = ? AND enterprise_id = ? AND deleted_flag = 0", params);
}
