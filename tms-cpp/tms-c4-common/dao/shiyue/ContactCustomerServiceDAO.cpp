#include "stdafx.h"
#include "ContactCustomerServiceDAO.h"
#include "SystemConfigMapper.h"

PtrSystemConfigDO ContactCustomerServiceDAO::selectPhoneConfig()
{
    const std::string sql =
        "SELECT system_config_id, config_name, config_key, config_value, "
        "remark, update_time, create_time "
        "FROM t_system_config "
        "WHERE config_key = ? "
        "LIMIT 1";

    return sqlSession->executeQueryOne<PtrSystemConfigDO>(
        sql,
        SystemConfigMapper(),
        "%s",
        std::string(SystemConfigDO::CUSTOMER_SERVICE_TELEPHONE_KEY)
    );
}
