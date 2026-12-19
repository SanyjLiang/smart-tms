#pragma once
#ifndef _WAYBILLDAO_H_
#define _WAYBILLDAO_H_

#include <list>
#include "BaseDAO.h"
#include "domain/do/Celine/WaybillDO.h"
#include "domain/do/Celine/WaybillPathDO.h"

/**
 * 运单数据操作类（t_waybill / t_waybill_path 两张表）
 */
class CelineWaybillDAO : public BaseDAO
{
public:
	// 根据运单编号查询运单
	PtrWaybillDO selectByNumber(const string& waybillNumber);
	// 修改运单装/卸货时间（t_waybill 主表，两个时间一起更新）
	int updateLoadUnloadTime(const int64_t& waybillId, const string& loadTime, const string& unloadTime);
	// 只修改装货时间，卸货时间列保持原值不动
	int updateLoadTime(const int64_t& waybillId, const string& loadTime);
	// 只修改卸货时间，装货时间列保持原值不动
	int updateUnloadTime(const int64_t& waybillId, const string& unloadTime);
	// 修改运单路径节点地址（t_waybill_path，按运单ID+节点类型唯一定位一行）
	int updateAddressByType(const string& waybillId, const int type, const string& address);
};

#endif // !_WAYBILLDAO_H_
