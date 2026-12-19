package com.zeroone.star.project.vo.j3.goods;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：Goods列表显示对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j3
 * @since 2026-11-21
 */
@Data
@Schema(description = "Goods列表显示对象")
public class GoodsVO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "货物ID", example = "1")
    private Long goodsId;

    @Schema(description = "货物名称", example = "家用电器")
    private String goodsName;

    @Schema(description = "货物类型", example = "普货")
    private String goodsType;

    @Schema(description = "排序", example = "0")
    private Integer sort;

    @Schema(description = "创建人名称", example = "张明")
    private String createUserName;

    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @Schema(description = "创建时间", example = "2026-11-20 10:00:00")
    private LocalDateTime createTime;
}
