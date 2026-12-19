package com.zeroone.star.tmsShipper.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;
import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 货主负责人关联实体（客服/业务负责人）
 * </p>
 *
 * @author ayou
 * @since 2026-11-24
 */
@Data
@TableName("t_shipper_principal")
public class ShipperPrincipal implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 主键ID
     */
    @TableId(value = "principal_id", type = IdType.ASSIGN_ID)
    private Long principalId;

    /**
     * 往来机构id（货主id）
     */
    private Long shipperId;

    /**
     * 员工ID
     */
    private Long employeeId;

    /**
     * 类型 1客服
     */
    private Integer type;

    /**
     * 创建时间
     */
    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}