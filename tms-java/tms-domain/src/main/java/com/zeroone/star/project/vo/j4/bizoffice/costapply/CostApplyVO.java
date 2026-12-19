package com.zeroone.star.project.vo.j4.bizoffice.costapply;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;
import java.math.BigDecimal;
import java.util.Date;

/**
 * <p>
 * 费用申请表格行数据（分页）VO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author MaxEliott
 * @Version 1.0.0
 */

@Data
@Schema(description = "费用申请VO")
public class CostApplyVO {
    @Schema(description = "费用ID", example = "1")
    private Long applyId;

    @Schema(description = "费用编号", example = "FYSQ202611190004")
    private String applyNo;

    @Schema(description = "状态(1待审核 2审核通过 3审核驳回)", example = "1")
    private Integer status;

    @Schema(description = "所在部门名称")
    private String deptName;

    @Schema(description = "申请人名称", example = "张三")
    private String applyUserName;

    @Schema(description = "申请说明（备注）", example = "出差差旅费报销")
    private String remark;

    @Schema(description = "申请日期", example = "2026-11-19 10:00:00")
    @JsonFormat(pattern = "yyyy-MM-dd", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private Date applyDate;

    @Schema(description = "申请金额", example = "1200.0000")
    private BigDecimal totalAmount;

    @Schema(description = "创建时间", example = "2026-11-19 10:00:00")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private Date createTime;
}
