package com.zeroone.star.bizoffice.entity.costapply;
import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.math.BigDecimal;
import java.util.Date;

@Data
@TableName("t_oa_cost_apply")
public class OaCostApplyDO {

    /** 费用ID，由 MyBatis-Plus 雪花算法生成（库表未自增） */
    @TableId(type = IdType.ASSIGN_ID)
    private Long applyId;

    /** 费用编号 */
    private String applyNo;

    /** 申请日期 */
    private Date applyDate;

    /** 状态 */
    private Integer status;

    /** 所在企业ID */
    private Long enterpriseId;

    /** 所在部门ID */
    private Long departmentId;

    /** 申请人ID */
    private Long applyUserId;

    /** 申请金额 */
    private BigDecimal totalAmount;

    /** 备注 */
    private String remark;

    /** 创建人ID */
    private Long createUserId;

    /** 创建人名称 */
    private String createUserName;

    /** 创建时间 */
    private Date createTime;

    /** 更新时间 */
    private Date updateTime;
}
