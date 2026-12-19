package com.zeroone.star.project.vo.j2.sm.em;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.time.LocalDateTime;

/**
 * <p>
 * 描述：企业详情显示对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 阿伟学长
 * @version 1.0.0
 */
@Schema(description = "企业详情显示对象")
@Data
public class EnterpriseDetailVO {
    /**
     * 企业ID
     */
    @Schema(description = "企业ID", example = "5", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long enterpriseId;

    /**
     * 企业Logo
     */
    @Schema(description = "企业Logo", example = "pu/common/logo_zy.png")
    private String enterpriseLogo;

    /**
     * 企业名称
     */
    @Schema(description = "企业名称", example = "零壹平台运营中心", requiredMode = Schema.RequiredMode.REQUIRED)
    private String enterpriseName;

    /**
     * 企业类型 1非网络货运平台企业 2网络货运平台企业
     */
    @Schema(description = "企业类型 1非网络货运平台企业 2网络货运平台企业", example = "2")
    private Integer type;

    /**
     * 是否平台端账号 0否 1是
     */
    @Schema(description = "是否平台端账号 0否 1是", example = "1")
    private Integer platformFlag;

    /**
     * 禁用状态 0启用 1禁用
     */
    @Schema(description = "禁用状态 0启用 1禁用", example = "0")
    private Integer disabledFlag;

    /**
     * 企业简称
     */
    @Schema(description = "企业简称", example = "平台运营")
    private String enterpriseShortName;

    /**
     * 企业访问密钥，需脱敏后返回
     */
    @Schema(description = "企业访问密钥", example = "platform_20250501")
    private String accessKey;

    /**
     * 统一社会信用代码
     */
    @Schema(description = "统一社会信用代码", example = "91110108MA01PLATFM", requiredMode = Schema.RequiredMode.REQUIRED)
    private String unifiedSocialCreditCode;

    /**
     * 道路运输经营许可证
     */
    @Schema(description = "道路运输经营许可证", example = "京交运管许可字110108001234")
    private String networkFreightTransportCode;

    /**
     * 营业执照，存储 t_file.file_key
     */
    @Schema(description = "营业执照，存储 t_file.file_key", example = "pu/common/license_zy.png")
    private String businessLicense;

    /**
     * 联系人
     */
    @Schema(description = "联系人", example = "平台管理员", requiredMode = Schema.RequiredMode.REQUIRED)
    private String contact;

    /**
     * 联系人电话
     */
    @Schema(description = "联系人电话", example = "4001234567", requiredMode = Schema.RequiredMode.REQUIRED)
    private String contactPhone;

    /**
     * 邮箱
     */
    @Schema(description = "邮箱", example = "platform@zhiyun.com")
    private String email;

    /**
     * 省份编码，编辑时回填地区级联
     */
    @Schema(description = "省份编码，编辑时回填地区级联", example = "110000")
    private String province;

    /**
     * 省份名称
     */
    @Schema(description = "省份名称", example = "北京市")
    private String provinceName;

    /**
     * 城市编码，编辑时回填地区级联
     */
    @Schema(description = "城市编码，编辑时回填地区级联", example = "110100")
    private String city;

    /**
     * 城市名称
     */
    @Schema(description = "城市名称", example = "北京市")
    private String cityName;

    /**
     * 区县编码，编辑时回填地区级联
     */
    @Schema(description = "区县编码，编辑时回填地区级联", example = "110108")
    private String district;

    /**
     * 区县名称
     */
    @Schema(description = "区县名称", example = "海淀区")
    private String districtName;

    /**
     * 详细地址
     */
    @Schema(description = "详细地址", example = "中关村大街1号科技大厦顶层")
    private String address;

    /**
     * 站点名称
     */
    @Schema(description = "站点名称", example = "零壹平台")
    private String websiteName;

    /**
     * 站点备案号
     */
    @Schema(description = "站点备案号", example = "京ICP备2025050005号")
    private String beiAnNo;

    /**
     * 域名列表，多个域名用逗号分割
     */
    @Schema(description = "域名列表，多个域名用逗号分割", example = "platform.zhiyun.com")
    private String domainName;

    /**
     * 站点描述
     */
    @Schema(description = "站点描述", example = "零壹TMS平台端管理")
    private String websiteDesc;

    /**
     * 创建人
     */
    @Schema(description = "创建人", example = "system")
    private String createUserName;

    /**
     * 创建时间
     */
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    @Schema(description = "创建时间", example = "2025-05-01 00:00:00")
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    @Schema(description = "更新时间", example = "2025-05-01 00:00:00")
    private LocalDateTime updateTime;

}