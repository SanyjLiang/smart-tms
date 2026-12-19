package com.zeroone.star.project.dto.j5.shipper;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

/**
 * <p>
 * 描述：货主业务关系，对应 zo_tms.t_shipper_type。
 * 该信息只存在于关系表，t_shipper 主表没有 shipper_type 列，新增/修改货主时必须单独维护。
 * 注意：该表没有 deleted_flag，不做逻辑删除。
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j5-kznf
 * @version 1.0.0
 */
@Data
@Schema(description = "货主业务关系")
public class ShipperTypeDTO {

    @Schema(description = "关系ID，新增时不传，修改时必传")
    private Long typeId;

    @Schema(description = "货主ID，t_shipper_type.shipper_id")
    private Long shipperId;

    @Schema(description = "往来机构类型：0客户 1工厂", example = "0", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "业务关系不能为空")
    private Integer shipperType;
}
