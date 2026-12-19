#pragma once
#ifndef _WAYBILL_VOUCHER_DAO_
#define _WAYBILL_VOUCHER_DAO_
#include "BaseDAO.h"
#include "../../domain/do/feng/WaybillVoucherLoadDO.h"
#include "../../domain/do/feng/WaybillDOLoad.h"
#include <oatpp/core/Types.hpp>
struct VoucherAndWaybillResult {
    PtrWaybillVoucherDO voucher;
    PtrWaybillDO waybill;
};

class WaybillVoucherDAO : public BaseDAO {
public:
    std::list<PtrWaybillVoucherDO> selectListByWaybillId(oatpp::Int64 waybillId);
    VoucherAndWaybillResult selectDetailByWaybillId(oatpp::Int64 waybillId);
    bool insert(const WaybillVoucherDO& voucherDO);
    bool updateWaybillPoundByType(oatpp::Int64 waybillId, int type, double poundQuantity, const std::string& timeValue);
};
#endif // !_WAYBILL_VOUCHER_DAO_
