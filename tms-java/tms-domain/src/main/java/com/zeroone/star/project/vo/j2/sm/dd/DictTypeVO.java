package com.zeroone.star.project.vo.j2.sm.dd;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.AllArgsConstructor;
import lombok.Data;
import lombok.NoArgsConstructor;

/**
 * <p>
 * 描述：字典类型列表展示数据
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 世界
 * @version 1.0.0
 */
@Data
@NoArgsConstructor
@AllArgsConstructor
@Schema(description = "字典类型列表展示数据")
public class DictTypeVO {

    @Schema(description = "字典类型ID，对应dict_key_id", example = "1")
    private Long dictKeyId;

    @Schema(description = "字典类型名称，对应key_name", example = "车辆类型")
    private String keyName;

    @Schema(description = "字典类型编码，对应key_code", example = "vehicle_type")
    private String keyCode;

    @Schema(description = "备注", example = "车辆类型分类")
    private String remark;

    @Schema(description = "该类型下未删除字典项的数量", example = "2")
    private Long itemCount;
}
