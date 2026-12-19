#pragma once
#ifndef _DRIVEROILCARDLIST_DAO_
#define _DRIVEROILCARDLIST_DAO_
#include "BaseDAO.h"

#include "../../domain/do/freedom/DriverOilCardListDO.h"
#include "../../domain/query/freedom/DriverOilCardListQuery.h"

/**
 * 司机油卡数据访问对象
 */
class DriverOilCardListDAO : public BaseDAO
{
public:
	/**
	 * 查询指定司机当前可用的油卡
	 *
	 * @param driverId 当前登录司机ID，由登录态获取，不能从前端传入
	 * @return 油卡列表
	 */
	std::list<DriverOilCardListDO> selectByDriverId(const std::string& driverId);
};
#endif // !_DRIVEROILCARDLIST_DAO_
