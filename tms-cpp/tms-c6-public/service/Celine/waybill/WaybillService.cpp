#include "stdafx.h"
#include "WaybillService.h"
#include "dao/Celine/waybill/WaybillDAO.h"
#include "service/syslog/SyslogReport.h"

// t_waybill_path.type 节点类型常量（1装货 2卸货；以数据字典实际取值为准，不符就改这里）
static const int PATH_TYPE_LOAD = 1;
static const int PATH_TYPE_UNLOAD = 2;
// t_waybill.waybill_status 允许修改的状态：10待接单 20运输中
static const int WAYBILL_STATUS_LOAD = 10;
static const int WAYBILL_STATUS_TRANSPORTING = 20;

WaybillDTO::Wrapper CelineWaybillService::modifyLoadUnload(const WaybillLoadUnloadDTO::Wrapper& dto)
{
	// ========== 1. 入参校验 ==========
	// 运单号必填
	if (!dto->waybillId || dto->waybillId->empty()) {
		return nullptr;
	}

	// 时间格式基本校验：datetime 标准长度 "yyyy-MM-dd HH:mm:ss" = 19 位
	if (dto->loadTime && !dto->loadTime->empty() && dto->loadTime->length() != 19) {
		return nullptr;
	}
	if (dto->unloadTime && !dto->unloadTime->empty() && dto->unloadTime->length() != 19) {
		return nullptr;
	}

	// ========== 2. 查运单并做状态校验 ==========
	CelineWaybillDAO dao;
	auto wb = dao.selectByNumber(dto->waybillId);
	if (!wb) {
		return nullptr; // 运单不存在
	}
	int status = wb->getWaybillStatus();

	if (status != WAYBILL_STATUS_LOAD && status != WAYBILL_STATUS_TRANSPORTING) {
		return nullptr; // 已完成(30)/作废(50)不允许修改
	}

	// ========== 3. 按实际传入的字段更新，没传的列完全不碰 ==========
	string loadTime;
	if (dto->loadTime) {
		loadTime = dto->loadTime.getValue("");
	}

	string unloadTime;
	if (dto->unloadTime) {
		unloadTime = dto->unloadTime.getValue("");
	}

	bool updated = false;

	// 只更新装货时间
	// 注意：MySQL 对"值未变化"的 UPDATE 返回 0 行，DAO 出错时也返回 0，两者不可区分，
	// 运单已在上面确认存在，这里不以返回行数判失败（出错时 DAO 会打印 ExecuteUpdate Exception）
	if (!loadTime.empty()) {
		dao.updateLoadTime(wb->getWaybillId(), loadTime);
		updated = true;
	}

	// 只更新卸货时间（不传时库里可能还是 NULL，不能拿空串去写 datetime 列）
	if (!unloadTime.empty()) {
		dao.updateUnloadTime(wb->getWaybillId(), unloadTime);
		updated = true;
	}

	// ========== 4. 更新路径表地址（传了才改对应节点行） ==========
	if (dto->loadAddress && !dto->loadAddress.getValue("").empty()) {
		dao.updateAddressByType(dto->waybillId, PATH_TYPE_LOAD, dto->loadAddress);
		updated = true;
	}

	if (dto->unloadAddress && !dto->unloadAddress.getValue("").empty()) {
		dao.updateAddressByType(dto->waybillId, PATH_TYPE_UNLOAD, dto->unloadAddress);
		updated = true;
	}

	// 一个字段都没传，视为非法请求
	if (!updated) {
		return nullptr;
	}

	// ========== 5. DO -> DTO 组装响应 ==========
	auto data = WaybillDTO::createShared();
	data->waybillId = wb->getWaybillNumber();
	// 回填更新后的真实值：传了新值用新值，没传沿用库里的原值
	// 库里该列为 NULL 时 Ptr 为空，DTO 字段保持 nullptr，序列化为 null
	if (!loadTime.empty()) {
		data->loadTime = loadTime;
	} else if (wb->getLoadTimePtr()) {
		data->loadTime = wb->getLoadTime();
	}

	if (!unloadTime.empty()) {
		data->unloadTime = unloadTime;
	} else if (wb->getUnloadTimePtr()) {
		data->unloadTime = wb->getUnloadTime();
	}

	data->status = status;

	// ========== 6. 写系统日志：修改装卸货属于"更新"操作 ==========
	// 只记录本次真正改动过的字段，日志服务不可用不影响主流程
	string changed;
	if (!loadTime.empty()) {
		changed += ZH_WORDS_GETTER("syslog.field.load-time");
		changed += " ";
	}
	if (!unloadTime.empty()) {
		changed += ZH_WORDS_GETTER("syslog.field.unload-time");
		changed += " ";
	}
	if (dto->loadAddress && !dto->loadAddress.getValue("").empty()) {
		changed += ZH_WORDS_GETTER("syslog.field.load-address");
		changed += " ";
	}
	if (dto->unloadAddress && !dto->unloadAddress.getValue("").empty()) {
		changed += ZH_WORDS_GETTER("syslog.field.unload-address");
		changed += " ";
	}

	string operateContent = ZH_WORDS_GETTER("syslog.operate.modify-load-unload");
	operateContent += ": ";
	operateContent += changed;

	reportWaybillOperateLog(SyslogOperator(), wb->getWaybillId(),
		"{\"waybill_no\":\"" + wb->getWaybillNumber() + "\"}",
		SYSLOG_OPERATE_UPDATE, operateContent);

	return data;
}
