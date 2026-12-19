package com.zeroone.star.project.dto.j2.sm.em;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.*;
import lombok.Data;

/**
 * 新增企业请求体
 */
@Schema(description = "新增企业传输数据对象")
@Data
public class EnterpriseAddDTO {

    /**
     * 企业名称
     */
    @NotBlank(message = "企业名称不能为空")
    @Size(max=255,message = "企业名称长度不能超过255")
    @Schema(description = "企业名称",example = "京东物流股份有限公司",requiredMode = Schema.RequiredMode.REQUIRED)
    private String enterpriseName;

    /**
     * 企业简称
     */
    @Size(max=50,message = "企业简称长度不能超过50")
    @Schema(description = "企业简称",example = "京东")
    private String enterpriseShortName;

    /**
     * 企业类型 类型 1非网络货运平台企业 2网络货运平台企业
     */
    @NotNull(message = "企业类型不能为空")
    @Min(value = 1,message = "企业类型只能为1/2")
    @Max(value = 2,message = "企业类型只能为1/2")
    @Schema(description = "企业类型类型 1非网络货运平台企业 2网络货运平台企业",example = "1",requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer type;

    /**
     * 企业Logo
     */
    @Size(max = 255, message = "企业Logo长度不能超过255")
    @Schema(description = "企业Logo")
    private String enterpriseLogo;

    /**
     * 统一社会信用码
     */
    @NotBlank(message = "统一社会信用码不能为空")
    @Pattern(regexp = "^[0-9A-HJ-NPQRTUWXY]{18}$",message = "统一社会信用码必须为18位")
    @Schema(description = "统一社会信用码",example = "91110108MA01PLATFM",requiredMode = Schema.RequiredMode.REQUIRED)
    private String unifiedSocialCreditCode;

    /**
     * 道路运输经营许可证
     */
    @Size(max = 255,message = "道路运输经营许可证长度不能超过255")
    @Schema(description = "道路运输经营许可证",example = "京交运管许可字110108001234")
    private String networkFreightTransportCode;

    /**
     * 营业执照
     */
    @Size(max = 255,message = "营业执照长度不能超过255")
    @Schema(description = "营业执照",example = "pu/common/license_zy.png")
    private String businessLicense;

    /**
     * 联系人
     */
    @NotBlank(message = "联系人不能为空")
    @Size(max = 100, message = "联系人长度不能超过100")
    @Schema(description = "联系人", example = "张明", requiredMode = Schema.RequiredMode.REQUIRED)
    private String contact;

    /**
     * 联系人电话
     */
    @NotBlank(message = "联系电话不能为空")
    @Pattern(regexp = "^[0-9+\\-() ]{6,20}$", message = "联系电话格式不正确")
    @Schema(description = "联系人电话", example = "13800138001", requiredMode = Schema.RequiredMode.REQUIRED)
    private String contactPhone;

    /**
     * 邮箱
     */
    @Email(message = "邮箱格式不正确")
    @Size(max = 100, message = "邮箱长度不能超过100")
    @Schema(description = "邮箱", example = "zhangming@zhiyun.com")
    private String email;

    /**
     * 省份编码，对应 t_area.area_code
     */
    @Size(max = 100, message = "省份编码长度不能超过100")
    @Schema(description = "省份编码，对应 t_area.area_code", example = "110000")
    private String province;

    /**
     * 城市编码，对应 t_area.area_code
     */
    @Size(max = 100, message = "城市编码长度不能超过100")
    @Schema(description = "城市编码，对应 t_area.area_code", example = "110100")
    private String city;

    /**
     * 区县编码，对应 t_area.area_code
     */
    @Size(max = 100, message = "区县编码长度不能超过100")
    @Schema(description = "区县编码，对应 t_area.area_code", example = "110108")
    private String district;

    /**
     * 详细地址
     */
    @Size(max = 255, message = "详细地址长度不能超过255")
    @Schema(description = "详细地址", example = "中关村大街1号科技大厦18层")
    private String address;

    /**
     * 站点名称
     */
    @Size(max = 100, message = "站点名称长度不能超过100")
    @Schema(description = "站点名称", example = "零壹TMS")
    private String websiteName;

    /**
     * 站点备案号
     */
    @Size(max = 50, message = "备案号长度不能超过50")
    @Schema(description = "站点备案号", example = "京ICP备2025010001号")
    private String beiAnNo;

    /**
     * 域名列表，多个域名用逗号分割
     */
    @Size(max = 500, message = "域名列表长度不能超过500")
    @Schema(description = "域名列表，多个域名用逗号分割", example = "zhiyun.com,www.zhiyun.com")
    private String domainName;

    /**
     * 站点描述
     */
    @Size(max = 500, message = "站点描述长度不能超过500")
    @Schema(description = "站点描述", example = "智慧物流运输管理平台")
    private String websiteDesc;

    /**
     * 是否平台端账号 0否 1是
     */
    @Min(value = 0, message = "是否平台端账号只能为0或1")
    @Max(value = 1, message = "是否平台端账号只能为0或1")
    @Schema(description = "是否平台端账号 0否 1是", example = "0")
    private Integer platformFlag;

    /**
     * 企业访问密钥，由管理端录入，可为空
     */
    @Size(max = 100, message = "Access Key长度不能超过100")
    @Pattern(regexp = "^(?!.*[\\u4e00-\\u9fa5\\u3000-\\u303f\\uff00-\\uffef]).*$",
            message = "Access Key不能为中文")
    @Schema(description = "企业访问密钥，由管理端录入，可为空", example = "platform_20250501")
    private String accessKey;


}
