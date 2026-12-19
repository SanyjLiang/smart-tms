package com.zeroone.star.bizoffice.entity.costapply;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.math.BigDecimal;
import java.util.Date;

@Data
@TableName("t_oa_cost_apply_item")
public class OaCostApplyItemDO {

    /** 主键ID，由 MyBatis-Plus 雪花算法生成（库表未自增） */
    @TableId(type = IdType.ASSIGN_ID)
    private Long applyItemId;

    /** 主表ID（费用申请单ID） */
    private Long applyId;

    /** 报销项目 */
    private String applyItemName;

    /** 报销金额 */
    private BigDecimal applyAmount;

    /** 备注 */
    private String remark;

    /** 创建时间 */
    private Date createTime;

    /** 更新时间 */
    private Date updateTime;
}
