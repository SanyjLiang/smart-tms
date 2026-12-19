#include "stdafx.h"
#include "domain/GlobalInclude.h"
#include "WaybillService.h"
#include "dao/DuckGraham/waybill/WaybillDAO.h" // 这里其实只用 BaseDAO 的方法，不需要专门写 DAO 查询
#include "SimpleDateTimeFormat.h"
#include "service/syslog/SyslogReport.h"

//bool WaybillService::modifySealNumber(const ModifySealNumberDTO::Wrapper& dto, const PayloadDTO& payload) 
//{
//    // 1. 组装DO数据
//    WaybillDO data;
//
//    // 2. 利用宏将DTO中的数据拷入DO，注意这里的字段名对应，具体看下面的 WaybillDO 假设
//    ZO_STAR_DOMAIN_DTO_TO_DO(data, dto, WaybillId, waybillId, LeadSealNumber, leadSealNumber);
//
//    // 3. 调用 DAO 执行更新
//    WaybillDAO dao;
//    return dao.update(data) == 1;
//}

bool WaybillService::modifySealNumber(const ModifySealNumberDTO::Wrapper& dto, const PayloadDTO& payload)
{
    if (!dto || !dto->waybillId || !dto->leadSealNumber) {
        return false;
    }

    long long id = dto->waybillId.getValue(0);
    std::string seal = dto->leadSealNumber.getValue("");

    // Step 1 of the flow: make sure the waybill exists
    WaybillDAO dao;
    if (!dao.existsById(id)) {
        return false;
    }

    // Seal number validation, column is varchar(1000)
    if (seal.empty() || seal.size() > 1000) {
        return false;
    }

    // Must affect exactly one row
    if (dao.updateSealNumber(id, seal) != 1) {
        return false;
    }

    // Report the seal number change to the syslog service (side channel, never blocks the main flow)
    reportWaybillOperateLog(syslogOperatorFromPayload(payload), id,
        "{\"lead_seal_number\":\"" + seal + "\"}",
        SYSLOG_OPERATE_UPDATE, ZH_WORDS_GETTER("syslog.operate.modify-seal-number"));

    return true;
}
