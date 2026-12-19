package com.zeroone.star.project.dto.j5.shipper;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

/**
 * <p>
 * 描述：货主负责人（客服）关系，对应 zo_tms.t_shipper_principal。
 * 与 t_shipper.customer_service_id 存在冗余：单客服场景下两处都要写，
 * 多客服场景以本表为准，主表字段存默认客服。
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j5-kznf
 * @version 1.0.0
 */
@Data
@Schema(description = "货主负责人关系")
public class ShipperPrincipalDTO {

    @Schema(description = "关系ID，新增时不传，修改时必传")
    private Long principalId;

    @Schema(description = "货主ID，t_shipper_principal.shipper_id")
    private Long shipperId;

    @Schema(description = "员工ID，t_shipper_principal.employee_id", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "负责人不能为空")
    private Long employeeId;

    @Schema(description = "类型：1客服", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "负责人类型不能为空")
    private Integer type;
}
