package com.zeroone.star.project.dto.j4.bizoffice.enterprise.bank;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * <p>
 * 描述：编辑银行信息
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "编辑OA银行信息")
public class BankUpdateDTO extends BankAddDTO {

    @Schema(description = "银行信息ID：雪花ID，必须按字符串回传（19 位，超出 JS 安全整数范围，不要用数字）",
            type = "string", example = "2124132801920163841", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "银行信息ID不能为空")
    private Long bankId;
}
