#include "stdafx.h"
#include "OilCardRechargeService.h"

#include "dao/oilcard/OilCardRechargeDAO.h"
#include "SimpleDateTimeFormat.h"
#include "id/SnowFlake.h"

ApplyOilCardRechargeVO::Wrapper
OilCardRechargeService::apply(
    const ApplyOilCardRechargeDTO::Wrapper& dto)
{
    WaybillOilCardRechargeApplyDO data;

    ZO_STAR_DOMAIN_DTO_TO_DO(
        data, dto,
        VehicleId, vehicleId,
        OilCardId, oilCardId,
        WaybillId, waybillId,
        Amount, amount,
        Remark, remark
    );

    auto id = SnowFlake::getInstance()->nextId();
    data.setRechargeApplyId(id);
    data.setRechargeApplyNo("OC" + std::to_string(id));
    data.setAuditStatus(1);
    data.setCreateTime(SimpleDateTimeFormat::format());
    data.setUpdateTime(SimpleDateTimeFormat::format());

    OilCardRechargeDAO dao;
    if (dao.insertApply(data) != 1)
    {
        return nullptr;
    }

    auto vo = ApplyOilCardRechargeVO::createShared();

    ZO_STAR_DOMAIN_DO_TO_DTO(
        vo, data,
        rechargeApplyId, RechargeApplyId,
        rechargeApplyNo, RechargeApplyNo,
        vehicleId, VehicleId,
        oilCardId, OilCardId,
        amount, Amount,
        remark, Remark,
        auditStatus, AuditStatus,
        createTime, CreateTime
    );

    vo->voucher = dto->voucher;
    vo->auditStatusName = ZH_WORDS_GETTER("oilCardRecharge.status.pending");

    return vo;
}

EditOilCardRechargeVO::Wrapper
OilCardRechargeService::edit(
    const EditOilCardRechargeDTO::Wrapper& dto)
{
    OilCardRechargeDAO dao;

    auto data = dao.selectById(
        dto->rechargeApplyId.getValue(0)
    );

    if (!data)
    {
        return nullptr;
    }

    data->setVehicleId(dto->vehicleId.getValue(0));
    data->setOilCardId(dto->oilCardId.getValue(0));
    data->setAmount(dto->amount.getValue(0));
    data->setRemark(dto->remark.getValue(""));
    data->setUpdateTime(SimpleDateTimeFormat::format());

    if (dao.updateApply(*data) != 1)
    {
        return nullptr;
    }

    auto vo = EditOilCardRechargeVO::createShared();

    ZO_STAR_DOMAIN_DO_TO_DTO_1(
        vo, data,
        rechargeApplyId, RechargeApplyId,
        rechargeApplyNo, RechargeApplyNo,
        vehicleId, VehicleId,
        oilCardId, OilCardId,
        amount, Amount,
        remark, Remark,
        auditStatus, AuditStatus,
        createTime, CreateTime
    );

    vo->voucher = dto->voucher;
    vo->auditStatusName = ZH_WORDS_GETTER("oilCardRecharge.status.pending");

    return vo;
}
