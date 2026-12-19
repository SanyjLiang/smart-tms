package com.zeroone.star.project.vo.j2.sm.dd;

import com.zeroone.star.project.dto.PageDTO;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * <p>
 * 描述：字典类型分页结果
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 世界
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "字典类型分页结果，total为符合查询条件的总数，typeCount为全部未删除类型数")
public class DictTypePageVO extends PageDTO<DictTypeVO> {

    @Schema(description = "全部未删除字典类型的数量，不受关键字和分页影响", example = "3")
    private Long typeCount;
}
