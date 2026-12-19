#pragma once
#ifndef C4_DRIVER_WAYBILL_OIL_CARD_RECHARGE_APPLY_DO_H
#define C4_DRIVER_WAYBILL_OIL_CARD_RECHARGE_APPLY_DO_H

#include "../DoInclude.h"
#include <cstdint>

class WaybillOilCardRechargeApplyDO : public BaseDO
{
    MYSQL_SYNTHESIZE(std::int64_t, rechargeApplyId, RechargeApplyId);
    MYSQL_SYNTHESIZE(std::string, rechargeApplyNo, RechargeApplyNo);
    MYSQL_SYNTHESIZE(int, orderType, OrderType);
    MYSQL_SYNTHESIZE(std::int64_t, enterpriseId, EnterpriseId);
    MYSQL_SYNTHESIZE(std::int64_t, nftEnterpriseId, NftEnterpriseId);
    MYSQL_SYNTHESIZE(std::int64_t, masterOilCardEnterpriseId, MasterOilCardEnterpriseId);
    MYSQL_SYNTHESIZE(std::int64_t, oilCardId, OilCardId);
    MYSQL_SYNTHESIZE(std::string, oilCardNo, OilCardNo);
    MYSQL_SYNTHESIZE(std::int64_t, waybillId, WaybillId);
    MYSQL_SYNTHESIZE(std::int64_t, driverId, DriverId);
    MYSQL_SYNTHESIZE(std::int64_t, vehicleId, VehicleId);
    MYSQL_SYNTHESIZE(double, amount, Amount);
    MYSQL_SYNTHESIZE(double, nftAmount, NftAmount);
    MYSQL_SYNTHESIZE(std::uint32_t, verificationFlag, VerificationFlag);
    MYSQL_SYNTHESIZE(std::string, verificationAttachment, VerificationAttachment);
    MYSQL_SYNTHESIZE(std::string, verificationRemark, VerificationRemark);
    MYSQL_SYNTHESIZE(std::int64_t, verificationUserId, VerificationUserId);
    MYSQL_SYNTHESIZE(std::string, verificationUserName, VerificationUserName);
    MYSQL_SYNTHESIZE(std::string, verificationTime, VerificationTime);
    MYSQL_SYNTHESIZE(std::uint32_t, rechargeFlag, RechargeFlag);
    MYSQL_SYNTHESIZE(std::string, rechargeAttachment, RechargeAttachment);
    MYSQL_SYNTHESIZE(std::int64_t, rechargeUserId, RechargeUserId);
    MYSQL_SYNTHESIZE(std::string, rechargeUserName, RechargeUserName);
    MYSQL_SYNTHESIZE(std::string, rechargeTime, RechargeTime);
    MYSQL_SYNTHESIZE(std::string, remark, Remark);
    MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
    MYSQL_SYNTHESIZE(std::int64_t, flowInstanceId, FlowInstanceId);
    MYSQL_SYNTHESIZE(std::uint32_t, addPreDistributionBalanceFlag, AddPreDistributionBalanceFlag);
    MYSQL_SYNTHESIZE(std::uint32_t, reducePreDistributionBalanceFlag, ReducePreDistributionBalanceFlag);
    MYSQL_SYNTHESIZE(std::uint32_t, disabledFlag, DisabledFlag);
    MYSQL_SYNTHESIZE(std::string, disabledRemark, DisabledRemark);
    MYSQL_SYNTHESIZE(std::int64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
    MYSQL_SYNTHESIZE(std::int64_t, masterOilCardId, MasterOilCardId);
    MYSQL_SYNTHESIZE(std::string, masterOilCardNo, MasterOilCardNo);
    MYSQL_SYNTHESIZE(std::string, masterOilCardEnterpriseName, MasterOilCardEnterpriseName);
    MYSQL_SYNTHESIZE(std::uint32_t, oilCardNftFlag, OilCardNftFlag);

public:
    WaybillOilCardRechargeApplyDO()
        : BaseDO("t_waybill_oil_card_recharge_apply")
    {
        MYSQL_ADD_FIELD_PK("recharge_apply_id", "ll", rechargeApplyId);
        MYSQL_ADD_FIELD_NULLABLE("recharge_apply_no", "s", rechargeApplyNo, false);
        MYSQL_ADD_FIELD_NULLABLE("order_type", "i", orderType, false);
        MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ll", enterpriseId, false);
        MYSQL_ADD_FIELD_NULLABLE("nft_enterprise_id", "ll", nftEnterpriseId, false);
        MYSQL_ADD_FIELD_NULLABLE("master_oil_card_enterprise_id", "ll", masterOilCardEnterpriseId, false);
        MYSQL_ADD_FIELD_NULLABLE("oil_card_id", "ll", oilCardId, false);
        MYSQL_ADD_FIELD_NULLABLE("oil_card_no", "s", oilCardNo, false);
        MYSQL_ADD_FIELD_NULLABLE("waybill_id", "ll", waybillId, false);
        MYSQL_ADD_FIELD_NULLABLE("driver_id", "ll", driverId, false);
        MYSQL_ADD_FIELD_NULLABLE("vehicle_id", "ll", vehicleId, false);
        MYSQL_ADD_FIELD_NULLABLE("amount", "d", amount, false);
        MYSQL_ADD_FIELD_NULLABLE("nft_amount", "d", nftAmount, false);
        MYSQL_ADD_FIELD_NULLABLE("verification_flag", "ui", verificationFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("verification_attachment", "s", verificationAttachment, true);
        MYSQL_ADD_FIELD_NULLABLE("verification_remark", "s", verificationRemark, true);
        MYSQL_ADD_FIELD_NULLABLE("verification_user_id", "ll", verificationUserId, true);
        MYSQL_ADD_FIELD_NULLABLE("verification_user_name", "s", verificationUserName, true);
        MYSQL_ADD_FIELD_NULLABLE("verification_time", "dt", verificationTime, true);
        MYSQL_ADD_FIELD_NULLABLE("recharge_flag", "ui", rechargeFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("recharge_attachment", "s", rechargeAttachment, true);
        MYSQL_ADD_FIELD_NULLABLE("recharge_user_id", "ll", rechargeUserId, true);
        MYSQL_ADD_FIELD_NULLABLE("recharge_user_name", "s", rechargeUserName, true);
        MYSQL_ADD_FIELD_NULLABLE("recharge_time", "dt", rechargeTime, true);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD_NULLABLE("audit_status", "i", auditStatus, false);
        MYSQL_ADD_FIELD_NULLABLE("flow_instance_id", "ll", flowInstanceId, true);
        MYSQL_ADD_FIELD_NULLABLE("add_pre_distribution_balance_flag", "ui", addPreDistributionBalanceFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("reduce_pre_distribution_balance_flag", "ui", reducePreDistributionBalanceFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("disabled_flag", "ui", disabledFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("disabled_remark", "s", disabledRemark, true);
        MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
        MYSQL_ADD_FIELD_NULLABLE("master_oil_card_id", "ll", masterOilCardId, true);
        MYSQL_ADD_FIELD_NULLABLE("master_oil_card_no", "s", masterOilCardNo, true);
        MYSQL_ADD_FIELD_NULLABLE("master_oil_card_enterprise_name", "s", masterOilCardEnterpriseName, true);
        MYSQL_ADD_FIELD_NULLABLE("oil_card_nft_flag", "ui", oilCardNftFlag, false);
    }

    WaybillOilCardRechargeApplyDO(WaybillOilCardRechargeApplyDO&&) = delete;
    WaybillOilCardRechargeApplyDO& operator=(WaybillOilCardRechargeApplyDO&&) = delete;
};

using PtrWaybillOilCardRechargeApplyDO = std::shared_ptr<WaybillOilCardRechargeApplyDO>;

#endif // C4_DRIVER_WAYBILL_OIL_CARD_RECHARGE_APPLY_DO_H