package com.zeroone.star.project.vo.j9.waybill;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * <p>
 * 运单路线地点信息显示对象
 * 对应数据库表 t_waybill_path
 * </p>
 *
 * @author mie
 * @since 2026-11-21
 */
@Data
@Schema(description = "运单路线地点信息")
public class WaybillPathVO implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 主键ID
     */
    @Schema(description = "路线地点ID", example = "1")
    private Long waybillPathId;

    /**
     * 运单ID
     * t_waybill_path.waybill_id 为 varchar(100)，故使用 String
     */
    @Schema(description = "运单ID", example = "1")
    private String waybillId;

    /**
     * 路线类型：1-提箱地点，2-装货地点，3-卸货地点，4-还箱地点
     */
    @Schema(description = "路线类型：1-提箱地点，2-装货地点，3-卸货地点，4-还箱地点", example = "2", allowableValues = {"1", "2", "3", "4"})
    private Integer type;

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

    /**
     * 联系人
     */
    @Schema(description = "联系人", example = "张三")
    private String contactName;

    /**
     * 联系电话
     */
    @Schema(description = "联系电话", example = "13800138000")
    private String contactPhone;

    /**
     * 经度
     */
    @Schema(description = "经度", example = "112.454041")
    private BigDecimal longitude;

    /**
     * 纬度
     */
    @Schema(description = "纬度", example = "34.619906")
    private BigDecimal latitude;

    /**
     * 创建时间
     */
    @Schema(description = "创建时间", example = "2026-11-21 09:00:00")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    @Schema(description = "更新时间", example = "2026-11-21 10:30:00")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime updateTime;
}
