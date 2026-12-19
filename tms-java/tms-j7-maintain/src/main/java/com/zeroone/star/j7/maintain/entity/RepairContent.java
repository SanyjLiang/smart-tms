package com.zeroone.star.j7.maintain.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：车辆维修内容表 DO，对应数据表 t_repair_content
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 啵挨白
 * @version 1.0.0
 */
@Getter
@Setter
@ToString
@TableName("t_repair_content")
public class RepairContent implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 维修内容表ID
     */
    @TableId(value = "repair_content_id", type = IdType.ASSIGN_ID)
    private Long repairContentId;

    /**
     * 维修表ID
     */
    private Long repairId;

    /**
     * 维修内容
     */
    private String repairContent;

    /**
     * 维修费用
     */
    private BigDecimal repairAmount;

    /**
     * 创建时间
     */
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    private LocalDateTime updateTime;
}
