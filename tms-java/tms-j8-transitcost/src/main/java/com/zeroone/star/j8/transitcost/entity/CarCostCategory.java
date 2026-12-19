package com.zeroone.star.j8.transitcost.entity;

import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableLogic;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 自有车费用-支出费用分类（费用科目）
 * </p>
 * 新增/修改费用时，只传 categoryId，其余字段由本表带出
 *
 * @author changmeng
 * @since 2026-11-24
 */
@Getter
@Setter
@ToString
@TableName("t_car_cost_category")
public class CarCostCategory implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 分类ID
     */
    @TableId("category_id")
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
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    private LocalDateTime updateTime;
}
