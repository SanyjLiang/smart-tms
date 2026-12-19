package com.zeroone.star.project.dto.j9.order;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import java.util.List;
import lombok.Data;

/**
 * 批量修改货主请求。
 *
 * @author j9
 */
@Data
@Schema(description = "批量修改货主请求")
public class OrderBatchShipperDTO {

    /** 订单ID列表，一次最多100条。 */
    @Schema(description = "订单ID列表，一次最多100条", example = "[190001, 190002]", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotEmpty(message = "订单ID列表不能为空")
    @Size(max = 100, message = "一次最多处理100条订单")
    private List<@NotNull(message = "订单ID不能为空") Long> orderIds;

    /** 新货主ID。 */
    @Schema(description = "新货主ID", example = "1002", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "货主不能为空")
    @Positive
    private Long shipperId;

    /** 新客户联系人。 */
    @Schema(description = "新客户联系人", example = "王五")
    @Size(max = 100)
    private String shipperContact;

    /** 修改备注。 */
    @Schema(description = "修改备注", example = "客户主体变更")
    @Size(max = 200)
    private String remark;
}
