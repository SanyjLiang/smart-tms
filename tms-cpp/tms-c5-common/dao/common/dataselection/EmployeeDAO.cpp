/*
 Copyright Zero One Star. All rights reserved.

 @Author: Fengyue
 @Date: 2026/11/28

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
#include "EmployeeDAO.h"

namespace
{
    class EmployeeMapper : public Mapper<PtrEmployeeDO>
    {
    public:
        PtrEmployeeDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<EmployeeDO>();
            data->setEmployeeId(rs->getInt64("employee_id"));
            data->setLoginName(rs->getString("login_name"));
            data->setActualName(rs->getString("actual_name"));
            data->setPhone(rs->getString("phone"));
            data->setGender(rs->getBoolean("gender"));
            data->setDepartmentId(rs->getInt64("department_id"));
            data->setEnterpriseId(rs->getInt64("enterprise_id"));
            data->setAdministratorFlag(rs->getInt("administrator_flag"));
            data->setDisabledFlag(rs->getInt("disabled_flag"));
            data->setLeaveFlag(rs->getInt("leave_flag"));
            data->setDeletedFlag(rs->getInt("deleted_flag"));
            data->setCreateTime(rs->getString("create_time"));
            data->setUpdateTime(rs->getString("update_time"));
            return data;
        }
    };

    std::string buildCondition(const EmployeeNameQuery::Wrapper& query, int64_t enterpriseId, SqlParams& params)
    {
        std::string condition = " WHERE deleted_flag=0 AND disabled_flag=0 AND leave_flag=0 AND enterprise_id=?";
        SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
        if (query->actualName && !query->actualName->empty())
        {
            condition += " AND actual_name LIKE CONCAT('%',?,'%')";
            SQLPARAMS_PUSH(params, "s", std::string, query->actualName.getValue({}));
        }
        if (query->departmentId && query->departmentId.getValue(0) > 0)
        {
            condition += " AND department_id=?";
            SQLPARAMS_PUSH(params, "ll", int64_t, query->departmentId.getValue(0));
        }
        return condition;
    }
}

PtrEmployeeDO EmployeeDAO::queryById(int64_t employeeId)
{
    const std::string sql = "SELECT employee_id,login_name,actual_name,phone,gender,department_id,enterprise_id,"
                            "disabled_flag,leave_flag,deleted_flag,administrator_flag,create_time,update_time "
                            "FROM t_employee WHERE employee_id=? AND deleted_flag=0 AND disabled_flag=0 AND leave_flag=0";
    return sqlSession->executeQueryOne<PtrEmployeeDO>(sql, EmployeeMapper(), "%ll", employeeId);
}

PtrEmployeeDO EmployeeDAO::queryById(int64_t employeeId, int64_t enterpriseId)
{
    const std::string sql = "SELECT employee_id,login_name,actual_name,phone,gender,department_id,enterprise_id,"
                            "disabled_flag,leave_flag,deleted_flag,administrator_flag,create_time,update_time "
                            "FROM t_employee WHERE employee_id=? AND enterprise_id=? AND deleted_flag=0";
    return sqlSession->executeQueryOne<PtrEmployeeDO>(sql, EmployeeMapper(), "%ll%ll", employeeId, enterpriseId);
}

uint64_t EmployeeDAO::countPage(const EmployeeNameQuery::Wrapper& query, int64_t enterpriseId)
{
    SqlParams params;
    const std::string sql = "SELECT COUNT(*) FROM t_employee" + buildCondition(query, enterpriseId, params);
    return sqlSession->executeQueryNumerical(sql, params);
}

std::list<PtrEmployeeDO> EmployeeDAO::selectPage(const EmployeeNameQuery::Wrapper& query, int64_t enterpriseId)
{
    SqlParams params;
    std::string sql = "SELECT employee_id,login_name,actual_name,phone,gender,department_id,enterprise_id,"
                      "disabled_flag,leave_flag,deleted_flag,administrator_flag,create_time,update_time "
                      "FROM t_employee" + buildCondition(query, enterpriseId, params) + " ORDER BY employee_id DESC";
    const auto pageIndex = query->pageIndex.getValue(1);
    const auto pageSize = query->pageSize.getValue(10);
    sql += " LIMIT " + std::to_string((pageIndex - 1) * pageSize) + "," + std::to_string(pageSize);
    return sqlSession->executeQuery<PtrEmployeeDO>(sql, EmployeeMapper(), params);
}
