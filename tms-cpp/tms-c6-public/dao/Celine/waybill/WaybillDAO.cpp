/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 14:26:52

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
#include "WaybillDAO.h"
#include "WaybillMapper.h"

PtrWaybillDO CelineWaybillDAO::selectByNumber(const string& waybillNumber)
{
	// 显式列字段，禁止 select *；走 waybill_number 索引定位
	string sql = "SELECT waybill_id, waybill_number, load_time, unload_time, waybill_status FROM t_waybill WHERE waybill_number = ?";
	return sqlSession->executeQueryOne<PtrWaybillDO>(sql, WaybillMapper(), "%s", waybillNumber);
}

int CelineWaybillDAO::updateLoadUnloadTime(const int64_t& waybillId, const string& loadTime, const string& unloadTime)
{
	// 只更新本接口负责的列，不碰其他字段
	string sql = "UPDATE t_waybill SET load_time = ?, unload_time = ? WHERE waybill_id = ?";
	// %dt = 字符串按 datetime 传，%ll = int64 主键
	return sqlSession->executeUpdate(sql, "%dt%dt%ll", loadTime, unloadTime, waybillId);
}

int CelineWaybillDAO::updateLoadTime(const int64_t& waybillId, const string& loadTime)
{
	// 只装货时间一列，未传的卸货时间列完全不碰
	string sql = "UPDATE t_waybill SET load_time = ? WHERE waybill_id = ?";
	return sqlSession->executeUpdate(sql, "%dt%ll", loadTime, waybillId);
}

int CelineWaybillDAO::updateUnloadTime(const int64_t& waybillId, const string& unloadTime)
{
	// 只卸货时间一列，未传的装货时间列完全不碰
	string sql = "UPDATE t_waybill SET unload_time = ? WHERE waybill_id = ?";
	return sqlSession->executeUpdate(sql, "%dt%ll", unloadTime, waybillId);
}

int CelineWaybillDAO::updateAddressByType(const string& waybillId, const int type, const string& address)
{
	// waybill_id + type 两个条件唯一定位一行（装货行/卸货行）
	string sql = "UPDATE t_waybill_path SET address = ? WHERE waybill_id = ? AND type = ?";
	return sqlSession->executeUpdate(sql, "%s%s%i", address, waybillId, type);
}