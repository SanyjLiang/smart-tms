#pragma once

#ifndef _DRIVERBANKCARDLIST_DAO_
#define _DRIVERBANKCARDLIST_DAO_
#include "BaseDAO.h"

#include "../../domain/do/freedom/DriverBankCardListDO.h"

/**
 * 司机银行卡数据访问对象
 */
class DriverBankCardListDAO : public BaseDAO
{
public:
	/**
	 * 查询指定司机绑定的银行卡列表
	 *
	 * @param driverId 司机ID，来自登录 Token
	 * @return 银行卡列表
	 */
	std::list<DriverBankCardListDO> selectByDriverId(
		const std::string& driverId
	);
};

#endif // !_DRIVERBANKCARDLIST_DAO_
