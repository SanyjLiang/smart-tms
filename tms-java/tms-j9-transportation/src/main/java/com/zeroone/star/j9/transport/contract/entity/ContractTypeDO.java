package com.zeroone.star.j9.transport.contract.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableLogic;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * 合同类型表对应的数据库对象。
 *
 * @author L
 */
@Getter
@Setter
@ToString
@TableName("t_contract_type")
public class ContractTypeDO implements Serializable {

    private static final long serialVersionUID = 1L;

    /** 合同类型ID */
    @TableId(value = "contract_type_id", type = IdType.ASSIGN_ID)
    private Long contractTypeId;

    /** 名称，数据库字段注释为“项目名称” */
    private String name;

    /** 排序 */
    private Integer seq;

    /** 备注 */
    private String remark;

    /** 合同模板ID */
    private Long templateId;

    /** 合同模板类型：1委托运输协议、5公路运输合同、10集装箱运输合同 */
    private Integer templateType;

    /** 删除状态：0未删除、1已删除 */
    @TableLogic(value = "0", delval = "1")
    private Integer deletedFlag;

    /** 创建时间 */
    private LocalDateTime createTime;

    /** 更新时间 */
    private LocalDateTime updateTime;

    /** 创建人ID */
    private Long createUserId;

    /** 创建人名称 */
    private String createUserName;
}