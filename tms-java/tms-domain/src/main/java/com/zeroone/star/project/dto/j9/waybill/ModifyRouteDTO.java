package com.zeroone.star.project.dto.j9.waybill;

import com.fasterxml.jackson.databind.annotation.JsonDeserialize;
import com.zeroone.star.project.support.j9.waybill.StrictLongDeserializer;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.Valid;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.PositiveOrZero;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.util.List;

/**
 * 修改运单路线快照请求，路线地点按pathList顺序提交。
 */
@Data
@Schema(description = "修改路线请求，对应t_waybill和t_waybill_path")
public class ModifyRouteDTO {

    @Schema(description = "运单ID", example = "1", defaultValue = "1",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "运单ID不能为空")
    @Positive(message = "运单ID必须大于0")
    @JsonDeserialize(using = StrictLongDeserializer.class)
    private Long waybillId;

    @Schema(description = "路线名称，对应t_waybill.route_name", example = "郑州至洛阳",
            defaultValue = "郑州至洛阳", maxLength = 200, requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "路线名称不能为空")
    @Size(max = 200, message = "路线名称不能超过200个字符")
    private String routeName;

    @Schema(description = "运输距离，对应t_waybill.distance，单位公里，整数",
            example = "150", defaultValue = "150", minimum = "0",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "运输距离不能为空")
    @PositiveOrZero(message = "运输距离不能小于0")
    @JsonDeserialize(using = StrictLongDeserializer.class)
    private Long distance;

    @Schema(description = "按运输顺序提交的路线地点，对应t_waybill_path",
            requiredMode = Schema.RequiredMode.REQUIRED)
    @NotEmpty(message = "路线地点不能为空")
    @Size(max = 100, message = "路线地点不能超过100个")
    @Valid
    private List<@NotNull(message = "路线地点不能为null") WaybillPathDTO> pathList;
}
