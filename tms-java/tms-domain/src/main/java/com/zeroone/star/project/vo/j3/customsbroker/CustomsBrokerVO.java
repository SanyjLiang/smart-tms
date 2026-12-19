package com.zeroone.star.project.vo.j3.customsbroker;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：CustomsBroker列表显示对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j3
 * @since 2026-11-21
 */
@Data
@Schema(description = "CustomsBroker列表显示对象")
public class CustomsBrokerVO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "报关行ID", example = "1001")
    private Long customsBrokerId;

    @Schema(description = "报关行简称", example = "中外运报关")
    private String customsBrokerShortName;

    @Schema(description = "报关行编号", example = "SINOTRANS")
    private String customsBrokerCode;

    @Schema(description = "报关行名称", example = "中外运报关有限公司")
    private String customsBrokerName;

    @Schema(description = "省份编码", example = "310000")
    private String province;

    @Schema(description = "省份名称", example = "上海市")
    private String provinceName;

    @Schema(description = "城市编码", example = "310100")
    private String city;

    @Schema(description = "城市名称", example = "上海市")
    private String cityName;

    @Schema(description = "区县编码", example = "310115")
    private String district;

    @Schema(description = "区县名称", example = "浦东新区")
    private String districtName;

    @Schema(description = "详细地址", example = "浦东新区机场大道100号")
    private String address;

    @Schema(description = "联系人", example = "李伟")
    private String contact;

    @Schema(description = "联系人电话", example = "021-58881234")
    private String contactPhone;

    @Schema(description = "备注", example = "空运报关业务")
    private String remark;

    @Schema(description = "禁用状态（0启用 1禁用）", example = "0")
    private Integer disabledFlag;

    @Schema(description = "创建人名称", example = "张明")
    private String createUserName;

    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @Schema(description = "创建时间", example = "2026-11-20 10:00:00")
    private LocalDateTime createTime;
}
