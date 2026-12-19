#pragma once

#ifndef _DEPARTMENT_DO_H_
#define _DEPARTMENT_DO_H_

#include "../DoInclude.h"
#include <cstdint>

class DepartmentDO : public BaseDO
{
    MYSQL_SYNTHESIZE(uint64_t, departmentId, DepartmentId);
    
    MYSQL_SYNTHESIZE(std::string, name, Name);
    
    MYSQL_SYNTHESIZE(uint64_t, managerId, ManagerId);
    
    MYSQL_SYNTHESIZE(uint64_t, parentId, ParentId);
    
    MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
    
    MYSQL_SYNTHESIZE(int32_t, sort, Sort);
   
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    DepartmentDO() : BaseDO("t_department")
    {
        MYSQL_ADD_FIELD_PK("department_id", "ull", departmentId);
        MYSQL_ADD_FIELD("name", "s", name);
        MYSQL_ADD_FIELD_NULLABLE("manager_id", "ull", managerId, true);
        MYSQL_ADD_FIELD("parent_id", "ull", parentId);
        MYSQL_ADD_FIELD("enterprise_id", "ull", enterpriseId);
        MYSQL_ADD_FIELD("sort", "i", sort);
        MYSQL_ADD_FIELD("update_time", "dt", updateTime);
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
    }
};

typedef std::shared_ptr<DepartmentDO> PtrDepartmentDO;

#endif 
