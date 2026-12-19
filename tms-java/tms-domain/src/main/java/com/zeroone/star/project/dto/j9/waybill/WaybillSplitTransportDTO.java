package com.zeroone.star.project.dto.j9.waybill;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;

/**
 * <p>
 * 新增运单-分段运输地点参数
 * 对应参考前端 schedule-modal.vue 的 splitTransportForm
 * </p>
 *
 * @author mie
 * @since 2026-11-21
 */
@Data
@Schema(description = "新增运单-分段运输地点参数")
public class WaybillSplitTransportDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 省份
     */
    @Schema(description = "省份编码", example = "410000")
    private String province;

    /**
     * 省份名称
     */
    @Schema(description = "省份名称", example = "河南省")
    private String provinceName;

    /**
     * 市
     */
    @Schema(description = "城市编码", example = "410300")
    private String city;

    /**
     * 城市名称
     */
    @Schema(description = "城市名称", example = "洛阳市")
    private String cityName;

    /**
     * 区县
     */
    @Schema(description = "区县编码", example = "410305")
    private String district;

    /**
     * 区县名称
     */
    @Schema(description = "区县名称", example = "涧西区")
    private String districtName;

    /**
     * 详细地址
     */
    @Schema(description = "详细地址", example = "华山路与中州西路交叉口")
    private String address;
}
