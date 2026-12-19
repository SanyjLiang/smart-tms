package com.zeroone.star.project.dto.j1.menu;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import lombok.Data;
import lombok.EqualsAndHashCode;

@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "修改菜单")
public class MenuModifyDTO extends MenuAddDTO{
    @Schema(description = "要修改的菜单 ID", example = "26",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull
    @Positive
    private Long menuId;
}
