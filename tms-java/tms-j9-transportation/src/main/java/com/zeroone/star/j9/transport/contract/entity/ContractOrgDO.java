package com.zeroone.star.j9.transport.contract.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * 合同签署企业信息表对应的数据库对象。
 *
 * @author L
 */
@Getter
@Setter
@ToString
@TableName("t_contract_org")
public class ContractOrgDO implements Serializable {

    private static final long serialVersionUID = 1L;

    /** 合同签署企业记录ID */
    @TableId(value = "contract_org_id", type = IdType.ASSIGN_ID)
    private Long contractOrgId;

    /** 合同ID */
    private Long contractId;

    /** 个人手机号、邮箱或机构名称 */
    private String account;

    /** 组织机构证件号 */
    private String certNo;

    /** 组织机构证件类型 */
    private String certType;

    /** 法定代表人姓名 */
    private String legalRepName;

    /** 法定代表人证件号 */
    private String legalRepCertNo;

    /** 法定代表人证件类型 */
    private String legalRepCertType;

    /** 创建时间 */
    private LocalDateTime createTime;

    /** 更新时间 */
    private LocalDateTime updateTime;
}