package com.zeroone.star.project.vo.j9.order;

import io.swagger.v3.oas.annotations.media.Schema;
import java.math.BigDecimal;
import lombok.Data;

/**
 * 订单路线地点展示信息。
 *
 * @author j9
 */
@Data
@Schema(description = "订单路线地点展示信息")
public class OrderPathVO {

    /** 订单地点ID。 */
    @Schema(description = "订单地点ID", example = "190003")
    private Long orderPathId;

    /** 地点类型：1-提箱，2-装货，3-卸货，4-还箱。 */
    @Schema(description = "地点类型：1-提箱，2-装货，3-卸货，4-还箱", example = "2", allowableValues = {"1", "2", "3", "4"})
    private Integer type;

    /** 省份编码。 */
    @Schema(description = "省份编码", example = "410000")
    private String province;

    /** 省份名称。 */
    @Schema(description = "省份名称", example = "河南省")
    private String provinceName;

    /** 城市编码。 */
    @Schema(description = "城市编码", example = "410100")
    private String city;

    /** 城市名称。 */
    @Schema(description = "城市名称", example = "郑州市")
    private String cityName;

    /** 区县编码。 */
    @Schema(description = "区县编码", example = "410105")
    private String district;

    /** 区县名称。 */
    @Schema(description = "区县名称", example = "金水区")
    private String districtName;

    /** 详细地址。 */
    @Schema(description = "详细地址", example = "物流园一号仓库")
    private String address;

    /** 联系人。 */
    @Schema(description = "联系人", example = "张三")
    private String contactName;

    /** 联系电话。 */
    @Schema(description = "联系电话", example = "13800000000")
    private String contactPhone;

    /** 经度。 */
    @Schema(description = "经度", example = "113.625368")
    private BigDecimal longitude;

    /** 纬度。 */
    @Schema(description = "纬度", example = "34.746599")
    private BigDecimal latitude;
}
