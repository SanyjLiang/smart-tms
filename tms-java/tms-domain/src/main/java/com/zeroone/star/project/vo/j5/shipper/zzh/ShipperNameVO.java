package com.zeroone.star.project.vo.j5.shipper.zzh;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * 描述：货主名称列表项（供下拉/名称选择使用）
 * @author j5-zzh
 * @version 1.0.0
 */
@Data
@Schema(description = "货主名称列表项")
public class ShipperNameVO {

    @Schema(description = "货主id（选中后回传用，原型名称列未显示，属最小必需假设）")
    private Long shipperId;

    @Schema(description = "货主简称", example = "易迅科技")
    private String shortName;

    @Schema(description = "货主名称", example = "易迅科技有限公司")
    private String consignor;
}
