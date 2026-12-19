package com.zeroone.star.project.dto.j2.sl.cl;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * <p>描述：修改更新日志传输对象</p>
 *
 * @author 你的名字
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "修改更新日志")
public class ChangeLogModifyDTO extends ChangeLogAddDTO {

    @Schema(description = "更新日志ID", example = "1847362512345678901")
    @NotNull(message = "更新日志ID不能为空")
    private Long changeLogId;
}
