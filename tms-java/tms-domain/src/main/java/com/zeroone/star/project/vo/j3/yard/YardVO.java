package com.zeroone.star.project.vo.j3.yard;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：Yard列表显示对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j3
 * @since 2026-11-21
 */
@Data
@Schema(description = "Yard列表显示对象")
public class YardVO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "堆场ID", example = "1001")
    private Long yardId;

    @Schema(description = "堆场名称", example = "上海洋山堆场")
    private String yardName;

    @Schema(description = "堆场编号", example = "YARD-SH-01")
    private String yardCode;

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

    @Schema(description = "详细地址", example = "洋山深水港物流园区1号")
    private String address;

    @Schema(description = "联系人", example = "赵磊")
    private String contact;

    @Schema(description = "联系人电话", example = "021-58885678")
    private String contactPhone;

    @Schema(description = "禁用状态（0启用 1禁用）", example = "0")
    private Integer disabledFlag;

    @Schema(description = "创建人名称", example = "张明")
    private String createUserName;

    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @Schema(description = "创建时间", example = "2026-11-20 10:00:00")
    private LocalDateTime createTime;
}
