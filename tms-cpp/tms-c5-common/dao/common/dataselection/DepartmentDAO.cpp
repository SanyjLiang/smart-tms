/*
 Copyright Zero One Star. All rights reserved.

 @Author: Li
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
#include "DepartmentDAO.h"

namespace
{
    class DepartmentMapper : public Mapper<PtrDepartmentDO>
    {
    public:
        PtrDepartmentDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<DepartmentDO>();
            data->setDepartmentId(rs->getInt64("department_id"));
            data->setName(rs->getString("name"));
            data->setManagerId(rs->getInt64("manager_id"));
            data->setParentId(rs->getInt64("parent_id"));
            data->setEnterpriseId(rs->getInt64("enterprise_id"));
            data->setSort(rs->getInt("sort"));
            data->setUpdateTime(rs->getString("update_time"));
            data->setCreateTime(rs->getString("create_time"));
            return data;
        }
    };

    class DepartmentIdMapper : public Mapper<int64_t>
    {
    public:
        int64_t mapper(ResultSet* rs) const override { return rs->getInt64(1); }
    };
}

PtrDepartmentDO DepartmentDAO::queryById(int64_t departmentId)
{
    const std::string sql = "SELECT department_id,name,manager_id,parent_id,enterprise_id,sort,update_time,create_time "
                            "FROM t_department WHERE department_id=?";
    return sqlSession->executeQueryOne<PtrDepartmentDO>(sql, DepartmentMapper(), "%ll", departmentId);
}

std::list<int64_t> DepartmentDAO::queryDescendantIds(int64_t departmentId, int64_t enterpriseId)
{
    const std::string sql =
        "WITH RECURSIVE dept_tree AS ("
        " SELECT department_id FROM t_department WHERE department_id=? AND enterprise_id=?"
        " UNION ALL"
        " SELECT d.department_id FROM t_department d INNER JOIN dept_tree t ON d.parent_id=t.department_id"
        " WHERE d.enterprise_id=?"
        ") SELECT department_id FROM dept_tree";
    return sqlSession->executeQuery<int64_t>(sql, DepartmentIdMapper(), "%ll%ll%ll", departmentId, enterpriseId, enterpriseId);
}
