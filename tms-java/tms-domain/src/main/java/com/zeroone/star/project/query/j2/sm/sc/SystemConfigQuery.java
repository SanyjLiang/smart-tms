package com.zeroone.star.project.query.j2.sm.sc;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;
import lombok.ToString;


@Schema(description = "系统参数查询条件对象")
@Data
@ToString(callSuper = true)
@EqualsAndHashCode(callSuper = true)
public class SystemConfigQuery extends PageQuery {

    /**
     * 参数名称，模糊匹配，可不传（不传表示不按名称过滤）
     */
    @Schema(description = "参数名称，模糊查询", example = "密码")
    private String configName;

    /**
     * 参数键，模糊匹配，可不传（不传表示不按键过滤）
     */
    @Schema(description = "参数键，模糊查询", example = "super")
    private String configKey;
}
