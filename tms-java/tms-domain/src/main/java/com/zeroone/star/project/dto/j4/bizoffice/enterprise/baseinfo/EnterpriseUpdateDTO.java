package com.zeroone.star.project.dto.j4.bizoffice.enterprise.baseinfo;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

/**
 * <p>
 * 描述：更新企业信息数据传输对象（基础信息）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 读者
 * @version 1.0.0
 */
@Data
@Schema(description = "更新企业信息数据传输对象")
public class EnterpriseUpdateDTO {

    @Schema(description = "企业Id", example = "2", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "企业Id不能为空")
    private Long enterpriseId;

    @Schema(description = "企业名称", example = "智运物流")
    @NotBlank(message = "企业名称不能为空")
    private String enterpriseName;

    @Schema(description = "企业简称", example = "智运")
    private String enterpriseShortName;

    @Schema(description = "企业Logo")
    private String enterpriseLogo;

    @Schema(description = "统一社会信用代码", example = "4029222124324")
    private String unifiedSocialCreditCode;

    @Schema(description = "道路运输经营许可证")
    private String networkFreightTransportCode;

    @Schema(description = "联系人", example = "1024lab")
    private String contact;

    @Schema(description = "联系人电话", example = "13700000001")
    private String contactPhone;

    @Schema(description = "邮箱")
    private String email;

    @Schema(description = "省份", example = "440000")
    private Integer province;

    @Schema(description = "省份名称")
    private String provinceName;

    @Schema(description = "市")
    private Integer city;

    @Schema(description = "城市名称")
    private String cityName;

    @Schema(description = "区县")
    private Integer district;

    @Schema(description = "区县名称")
    private String districtName;

    @Schema(description = "详细地址")
    private String address;

    @Schema(description = "营业执照")
    private String businessLicense;

    @Schema(description = "站点名称", example = "智运TMS")
    private String websiteName;

    @Schema(description = "站点备案号")
    private String beiAnNo;

    @Schema(description = "类型", example = "1")
    private Integer type;

    @Schema(description = "是否平台端账号", example = "false")
    private Boolean platformFlag;

    @Schema(description = "禁用状态（false 启用，true 禁用）", example = "false")
    private Boolean disabledFlag;
}
