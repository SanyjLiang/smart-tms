/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/30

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
#include "MyDAO.h"
#include "MyMapper.h"
#include "DbInit.h"
#include "oatpp/web/protocol/http/Http.hpp"

using Status = oatpp::web::protocol::http::Status;

MyDAO MyDAO::open() {
    OATPP_ASSERT_HTTP(DbInit::getConnPool(), Status::CODE_503, "Database unavailable");
    return MyDAO();
}

MyDAO::MyDAO() {
    auto connection = sqlSession->getConnection();
    OATPP_ASSERT_HTTP(connection, Status::CODE_503, "Database unavailable");
    std::unique_ptr<sql::Statement> statement(connection->createStatement());
    statement->execute("SET NAMES utf8mb4");
}

PtrSystemConfigDO MyDAO::selectAgreement(const std::string& key) {
    std::unique_ptr<sql::PreparedStatement> stmt(sqlSession->getConnection()->prepareStatement(
        "SELECT config_name, config_value, DATE(create_time) AS created_date, "
        "DATE(COALESCE(update_time, create_time)) AS updated_date FROM t_system_config "
        "WHERE config_key = ? ORDER BY COALESCE(update_time, create_time) DESC, system_config_id DESC LIMIT 1"));
    stmt->setString(1, key);
    std::unique_ptr<sql::ResultSet> rows(stmt->executeQuery());
    return rows->next() ? AgreementMapper().mapper(rows.get()) : nullptr;
}

PtrFeedbackDO MyDAO::selectFeedbackAuthor(std::int64_t id, const std::string& login) {
    std::unique_ptr<sql::PreparedStatement> stmt(sqlSession->getConnection()->prepareStatement(
        "SELECT employee_id AS user_id, actual_name AS user_name, department_id, 1 AS user_type "
        "FROM t_employee WHERE employee_id = ? AND login_name = ? AND disabled_flag = 0 AND deleted_flag = 0 AND leave_flag = 0 "
        "UNION ALL SELECT driver_id, driver_name, 0, 2 FROM t_driver "
        "WHERE driver_id = ? AND telephone = ? AND status = 1 AND deleted_flag = 0"));
    stmt->setInt64(1, id);
    stmt->setString(2, login);
    stmt->setInt64(3, id);
    stmt->setString(4, login);
    std::unique_ptr<sql::ResultSet> rows(stmt->executeQuery());
    if (!rows->next()) return nullptr;
    auto author = FeedbackAuthorMapper().mapper(rows.get());
    return rows->next() ? nullptr : author;
}
