package com.zeroone.star.project.dto.j4.bizoffice.enterprise.baseinfo;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

/**
 * <p>
 * 描述：更新域名设置数据传输对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 读者
 * @version 1.0.0
 */
@Data
@Schema(description = "更新域名设置数据传输对象")
public class EnterpriseDomainDTO {

    @Schema(description = "企业Id", example = "2", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "企业Id不能为空")
    private Long enterpriseId;

    @Schema(description = "域名列表，逗号分割（多个以英文逗号分隔）", example = "lab.tms.1024lab.net,localhost:60001", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "域名不能为空")
    private String domainName;
}
