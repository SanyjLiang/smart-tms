package com.zeroone.star.project.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableLogic;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;
import lombok.EqualsAndHashCode;
import lombok.experimental.Accessors;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 业务资料-合同类型DO，对应表 t_contract_type
 * </p>
 *
 * @author j3
 * @since 2026-11-24
 */
@Data
@EqualsAndHashCode(callSuper = false)
@Accessors(chain = true)
@TableName("t_contract_type")
public class ContractTypeDO implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 合同类型ID
     */
    @TableId(value = "contract_type_id", type = IdType.ASSIGN_ID)
    private Long contractTypeId;

    /**
     * 合同类型名称
     */
    @TableField("name")
    private String name;

    /**
     * 排序
     */
    @TableField("seq")
    private Integer seq;

    /**
     * 备注
     */
    @TableField("remark")
    private String remark;

    /**
     * 合同模板ID
     */
    @TableField("template_id")
    private Long templateId;

    /**
     * 合同模板类型
     * 1：委托运输协议
     * 5：公路运输合同
     * 10：集装箱运输合同
     */
    @TableField("template_type")
    private Integer templateType;

    /**
     * 删除状态：0未删除，1已删除
     */
    @TableLogic(value = "0", delval = "1")
    @TableField("deleted_flag")
    private Integer deletedFlag;

    /**
     * 创建时间
     */
    @TableField(value = "create_time", fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    @TableField(value = "update_time", fill = FieldFill.INSERT)
    private LocalDateTime updateTime;

    /**
     * 创建人ID
     */
    @TableField(value = "create_user_id", fill = FieldFill.INSERT)
    private Long createUserId;

    /**
     * 创建人姓名
     */
    @TableField(value = "create_user_name", fill = FieldFill.INSERT)
    private String createUserName;
}
