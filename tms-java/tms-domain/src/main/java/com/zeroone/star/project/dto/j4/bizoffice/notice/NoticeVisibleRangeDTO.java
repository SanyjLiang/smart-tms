package com.zeroone.star.project.dto.j4.bizoffice.notice;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotNull;
import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

/**
 * <p>
 * 描述：通知公告可见范围传输数据对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author akbycnt
 * @version 1.0.0
 */
@Data
@NoArgsConstructor
@AllArgsConstructor
@Schema(description = "通知公告可见范围传输数据对象")
public class NoticeVisibleRangeDTO {

    @Schema(description = "数据类型 1员工 2部门", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "数据类型不能为空")
    @Min(value = 1, message = "数据类型只能为1或2")
    @Max(value = 2, message = "数据类型只能为1或2")
    private Integer dataType;

    @Schema(description = "员工Id或部门Id", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "员工或部门Id不能为空")
    private Long dataId;

    @Schema(description = "员工或部门名称，查询详情时返回", example = "运输部")
    private String dataName;
}
