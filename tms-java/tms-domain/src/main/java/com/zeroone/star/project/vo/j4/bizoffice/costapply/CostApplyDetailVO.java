package com.zeroone.star.project.vo.j4.bizoffice.costapply;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;
import java.math.BigDecimal;
import java.util.Date;
import java.util.List;

/**
 * <p>
 * 费用明细弹窗头部VO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author MaxEliott
 * @Version 1.0.0
 */

@Data
@Schema(description = "费用明细VO")
public class CostApplyDetailVO {
//    @Schema(description = "申请ID")
//    private Long applyId;

    @Schema(description = "申请编号", example = "FYSQ202611190004")
    private String applyNo;

    @Schema(description = "申请日期")
    @JsonFormat(pattern = "yyyy-MM-dd", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd")
    private Date applyDate;

    @Schema(description = "所属部门名称")
    private String deptName;

    @Schema(description = "申请人名称")
    private String applyUserName;

    @Schema(description = "申请金额")
    private BigDecimal totalAmount;

    @Schema(description = "申请说明")
    private String remark;

    @Schema(description = "创建时间")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private Date createTime;

    @Schema(description = "费用明细列表")
    private List<CostApplyItemVO> itemList;

    @Schema(description = "费用明细操作记录列表")
    private List<CostApplyLogVO> logList;
}

