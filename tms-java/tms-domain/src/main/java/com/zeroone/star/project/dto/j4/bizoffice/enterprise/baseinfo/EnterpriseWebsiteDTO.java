package com.zeroone.star.project.dto.j4.bizoffice.enterprise.baseinfo;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

/**
 * <p>
 * 描述：更新站点描述数据传输对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 读者
 * @version 1.0.0
 */
@Data
@Schema(description = "更新站点描述数据传输对象")
public class EnterpriseWebsiteDTO {

    @Schema(description = "企业Id", example = "2", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "企业Id不能为空")
    private Long enterpriseId;

    @Schema(description = "站点描述（富文本HTML）")
    private String websiteDesc;
}
