package com.zeroone.star.j8.transitcost.entity;

import com.baomidou.mybatisplus.annotation.*;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.lang.reflect.Type;
import java.time.LocalDateTime;

/**
 * <p>
 * 费用科目数据对象(t_car_cost_category)
 * </p>
 *
 * @author smartass
 * @since 2026-11-23
 */
@Getter
@Setter
@ToString
@TableName("t_car_cost_category")
public class CostSubjectDO implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 分类ID
     */
    @TableId(value = "category_id", type = IdType.ASSIGN_ID)
    private Long categoryId;

    /**
     * 费用类型 10、现金 20、油费 30、ETC 40、尿素
     */
    private Byte costType;

    /**
     * 分类名称
     */
    private String categoryName;

    /**
     * 支付方式 1、现金 2、油卡 3、ETC卡
     */
    private Integer payMode;

    /**
     * 排序
     */
    private Integer sort;

    /**
     * 删除状态
     */
    @TableLogic
    private Byte deletedFlag;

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
