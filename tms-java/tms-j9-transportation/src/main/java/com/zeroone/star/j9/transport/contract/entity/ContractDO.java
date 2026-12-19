package com.zeroone.star.j9.transport.contract.entity;

import com.baomidou.mybatisplus.annotation.*;
import lombok.Getter;
import lombok.Setter;

import java.time.LocalDateTime;

@Getter
@Setter
@TableName("t_contract")
public class ContractDO {
    /** 合同ID */
    @TableId(value = "contract_id",type = IdType.ASSIGN_ID)
    private Long contractId;

    /** 企业ID */
    private Long enterpriseId;

    /** 合同编号 */
    private String contractCode;

    /** 合同名称 */
    private String contractName;

    /** 合同类型 */
    private Integer contractType;

    /** 到期日期 */
    private LocalDateTime expirationDate;

    /** 模板ID */
    private Long templateId;

    /** 合同负责人 */
    private Long responsibleUserId;

    /** 合同签署类型：1=线上签约，2=线下签约 */
    private Integer signType;

    /** 合同文件 */
    private String contractFile;

    /** 线上签署合同ID */
    private String onlineContractId;

    /** 签署人类型（货主/车队/司机） */
    private String signerType;

    /** 签署人账号ID */
    private String signerAccountsId;

    /** 签署人归属ID */
    private Long signerBelongId;

    /** 订单ID */
    private Long orderId;

    /** 订单编号 */
    private String orderNo;

    /** 运单ID */
    private Long waybillId;

    /** 运单号 */
    private String waybillNumber;

    /** 合同状态：0待签署、1已签署、2已作废 */
    private Integer status;

    /** 备注 */
    private String remark;

    /** 删除状态：0未删除、1已删除 */
    @TableLogic
    private Integer deletedFlag;

    /** 创建人ID */
    private Long createUserId;

    /** 更新人ID */
    private Long updateUserId;

    /** 创建时间 */
    private LocalDateTime createTime;

    /** 更新时间 */
    private LocalDateTime updateTime;
}
