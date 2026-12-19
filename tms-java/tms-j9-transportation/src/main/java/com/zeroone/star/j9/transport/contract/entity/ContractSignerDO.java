package com.zeroone.star.j9.transport.contract.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.time.LocalDateTime;

@Getter
@Setter
@TableName("t_contract_signer")
public class ContractSignerDO {
    /** 合同签署人ID */
    @TableId(value = "contract_signer_id", type = IdType.ASSIGN_ID)
    private Long contractSignerId;

    /** 合同ID */
    private Long contractId;

    /** 手机号/邮箱 */
    private String account;

    /** 姓名 */
    private String name;

    /** 证件号 */
    private String certNo;

    /** 个人证件类型 */
    private String certType;

    /** 银行卡号 */
    private String bankCardNo;

    /** 创建时间 */
    private LocalDateTime createTime;

    /** 更新时间 */
    private LocalDateTime updateTime;
}
