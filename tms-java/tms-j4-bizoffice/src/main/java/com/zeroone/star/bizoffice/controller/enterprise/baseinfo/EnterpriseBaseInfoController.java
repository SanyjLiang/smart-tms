package com.zeroone.star.bizoffice.controller.enterprise.baseinfo;


import com.zeroone.star.bizoffice.annotation.OperateLog;
import com.zeroone.star.bizoffice.service.enterprise.baseinfo.IEnterpriseBaseInfoService;
import com.zeroone.star.bizoffice.service.enterprise.baseinfo.impl.MsEnterpriseBaseInfoMapper;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.baseinfo.EnterpriseDomainDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.baseinfo.EnterpriseUpdateDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.baseinfo.EnterpriseWebsiteDTO;
import com.zeroone.star.project.j4.bizoffice.enterprise.baseinfo.EnterpriseBaseInfoApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.beseinfo.EnterpriseVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RequestParam;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：企业基本信息控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 读者
 * @version 1.0.0
 */
@RestController
@RequestMapping("/enterprise/baseinfo")
@Tag(name = "基础信息", description = "企业基础信息、域名与站点描述的查询和修改接口")
public class EnterpriseBaseInfoController implements EnterpriseBaseInfoApis {

    @Resource
    private IEnterpriseBaseInfoService enterpriseBaseInfoService;

    @Resource
    private MsEnterpriseBaseInfoMapper msEnterpriseBaseInfoMapper;


    /**
     * 接口功能：更新域名
     * 典型的分层配合：入参 EnterpriseDomainDTO，返回 JsonVO包装的更新结果;
     * @param enterpriseDomainDTO 带有域名信息
     * @return 更新结果
     */
    @Override
    @OperateLog(module = "企业基础信息", content = "更新企业域名")
    @PutMapping("/update-domain")
    @Operation(summary = "更新域名",
            description = "按企业ID更新企业可访问域名，多个域名用英文逗号分隔；已有域名会被整体覆盖")
    public JsonVO<String> updateDomain(@Validated @RequestBody EnterpriseDomainDTO enterpriseDomainDTO) {
        if (enterpriseBaseInfoService.updateById(msEnterpriseBaseInfoMapper.enterpriseDomainDtoToOaEnterpriseDo(enterpriseDomainDTO))) {
            return JsonVO.success(null);
        }
        return JsonVO.fail("更新域名失败");
    }

    /**
     * 接口功能：更新站点描述
     * 典型的分层配合：入参 EnterpriseWebsiteDTO，返回 JsonVO包装的更新结果;
     * @param enterpriseWebsiteDTO 带有企业ID与站点描述
     * @return 更新结果
     */
    @Override
    @OperateLog(module = "企业基础信息", content = "更新站点描述")
    @PutMapping("/update-website")
    @Operation(summary = "更新站点描述",
            description = "按企业ID更新站点描述，内容为富文本 HTML，用于企业站点首页展示")
    public JsonVO<String> updateWebsite(@Validated @RequestBody EnterpriseWebsiteDTO enterpriseWebsiteDTO) {
        if (enterpriseBaseInfoService.updateById(msEnterpriseBaseInfoMapper.enterpriseWebsiteDtoToOaEnterpriseDo(enterpriseWebsiteDTO))) {
            return JsonVO.success(null);
        }
        return JsonVO.fail("更新站点描述失败");
    }

    /**
     * 接口功能：获取企业信息
     * @param enterpriseId 企业ID
     * @return 企业信息
     */
    @Override
    @GetMapping("/query-enterprise")
    @Operation(summary = "获取企业信息",
            description = "按企业ID查询企业基础信息，返回企业名称、简称、联系人、地区、资质证照、站点信息与启停用状态等完整字段")
    public JsonVO<EnterpriseVO> queryEnterprise(
            @Parameter(description = "企业ID", required = true, example = "2")
            @RequestParam("enterpriseId") Long enterpriseId) {
        EnterpriseVO enterprise = enterpriseBaseInfoService.queryEnterprise(enterpriseId);
        return enterprise == null
                ? JsonVO.fail("企业信息不存在")
                : JsonVO.success(enterprise);
    }

    /**
     * 接口功能：更新企业信息
     * @param enterpriseUpdateDTO 企业信息修改数据
     * @return 更新结果
     */
    @Override
    @OperateLog(module = "企业基础信息", content = "更新企业信息")
    @PutMapping("/update-enterprise")
    @Operation(summary = "更新企业信息",
            description = "按企业ID更新企业基础信息，包含企业名称/简称、Logo、统一社会信用代码、联系人、地区、证照、站点信息与启停用状态")
    public JsonVO<String> updateEnterprise(
            @Validated @RequestBody EnterpriseUpdateDTO enterpriseUpdateDTO) {
        return enterpriseBaseInfoService.updateEnterprise(enterpriseUpdateDTO)
                ? JsonVO.success("更新成功")
                : JsonVO.fail("企业信息不存在或更新失败");
    }

}
