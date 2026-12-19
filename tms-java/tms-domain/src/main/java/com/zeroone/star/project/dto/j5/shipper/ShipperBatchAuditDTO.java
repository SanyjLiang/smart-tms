package com.zeroone.star.project.dto.j5.shipper;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.util.List;

/**
 * <p>
 * 描述：货主批量审核数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j5-kznf
 * @version 1.0.0
 */
@Data
@Schema(description = "货主批量审核数据对象")
public class ShipperBatchAuditDTO {
    @Schema(description = "待审核的货主ID集合", example = "[1001,1002]", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotEmpty(message = "请选择需要审核的货主")
    private List<Long> shipperIdList;

    @Schema(description = "审核状态：2审核通过，3审核驳回", example = "2", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "审核状态不能为空")
    @Min(value = 2, message = "审核状态只能传入2审核通过或3审核驳回")
    @Max(value = 3, message = "审核状态只能传入2审核通过或3审核驳回")
    private Integer auditStatus;

    @Schema(description = "审核备注，对应 t_shipper.audit_remark；审核驳回时建议填写驳回原因", example = "营业执照信息不完整")
    @Size(max = 1000, message = "审核备注最多1000个字符")
    private String auditRemark;
}