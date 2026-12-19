package com.zeroone.star.project.query.j5.shipper.clrdja;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import lombok.Data;

@Data
@Schema(description = "联系人分页查询参数")
public class ContactPageQuery extends PageQuery {
    @Schema(description = "货主ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank
    private Long shipperId;
}
