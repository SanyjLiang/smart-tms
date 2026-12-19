package com.zeroone.star.project.dto.j2.sm.em;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Email;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.Pattern;
import jakarta.validation.constraints.Size;
import lombok.Data;

/**
 * 修改企业请求数据，只提交需要修改的字段。
 */
@Data
@Schema(description = "修改企业传输数据对象")
public class EnterpriseUpdateDTO {

    @Min(value = 0, message = "版本号不能小于0")
    @Schema(description = "企业版本号，待版本迁移与接口约定确认后启用",
            example = "5")
    private Long version;

    @Size(max = 255, message = "企业名称长度不能超过255")
    @Pattern(regexp = "(?s).*\\S.*", message = "企业名称不能是空白")
    @Schema(description = "企业名称")
    private String enterpriseName;

    @Size(max = 50, message = "企业简称长度不能超过50")
    @Schema(description = "企业简称")
    private String enterpriseShortName;

    @Min(value = 1, message = "企业类型只能为1或2")
    @Max(value = 2, message = "企业类型只能为1或2")
    @Schema(description = "企业类型：1非网络货运平台企业，2网络货运平台企业")
    private Integer type;

    @Size(max = 255, message = "企业Logo长度不能超过255")
    @Schema(description = "企业Logo文件键")
    private String enterpriseLogo;

    @Pattern(regexp = "^[0-9A-HJ-NPQRTUWXY]{18}$",
            message = "统一社会信用代码格式不正确")
    @Schema(description = "统一社会信用代码")
    private String unifiedSocialCreditCode;

    @Size(max = 255, message = "道路运输经营许可证长度不能超过255")
    @Schema(description = "道路运输经营许可证")
    private String networkFreightTransportCode;

    @Size(max = 255, message = "营业执照长度不能超过255")
    @Schema(description = "营业执照文件键")
    private String businessLicense;

    @Size(max = 100, message = "联系人长度不能超过100")
    @Pattern(regexp = "(?s).*\\S.*", message = "联系人不能是空白")
    @Schema(description = "联系人")
    private String contact;

    @Pattern(regexp = "^[0-9+\\-() ]{6,20}$",
            message = "联系电话格式不正确")
    @Schema(description = "联系人电话")
    private String contactPhone;

    @Email(message = "邮箱格式不正确")
    @Size(max = 100, message = "邮箱长度不能超过100")
    @Schema(description = "邮箱")
    private String email;

    @Size(max = 100, message = "省份编码长度不能超过100")
    @Schema(description = "省份编码，对应t_area.area_code")
    private String province;

    @Size(max = 100, message = "城市编码长度不能超过100")
    @Schema(description = "城市编码，对应t_area.area_code")
    private String city;

    @Size(max = 100, message = "区县编码长度不能超过100")
    @Schema(description = "区县编码，对应t_area.area_code")
    private String district;

    @Size(max = 255, message = "详细地址长度不能超过255")
    @Schema(description = "详细地址")
    private String address;

    @Size(max = 100, message = "站点名称长度不能超过100")
    @Schema(description = "站点名称")
    private String websiteName;

    @Size(max = 50, message = "备案号长度不能超过50")
    @Schema(description = "站点备案号")
    private String beiAnNo;

    @Size(max = 500, message = "域名列表长度不能超过500")
    @Schema(description = "域名列表，多个域名用逗号分隔")
    private String domainName;

    @Size(max = 500, message = "站点描述长度不能超过500")
    @Schema(description = "站点描述")
    private String websiteDesc;
}