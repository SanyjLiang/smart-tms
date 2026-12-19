package com.zeroone.star.j9.transport.certificate;

import com.zeroone.star.j9.transport.certificate.service.CertificateService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j9.certificate.CertificateReminderSettingDTO;
import com.zeroone.star.project.j9.certificate.CertificateApis;
import com.zeroone.star.project.query.j9.certificate.CertificatePageQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j9.certificate.CertificateListVO;
import com.zeroone.star.project.vo.j9.certificate.CertificateReminderSettingVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.*;

/**
 * 到期证件控制器
 * 提供到期证件分页查询、到期时间设置查询与修改接口
 */
@RestController
@Tag(name = "到期证件", description = "到期证件接口")
@RequestMapping("/certificate")
public class CertificateController implements CertificateApis {

    /** 到期证件业务逻辑层 */
    @Resource
    private CertificateService certificateService;

    @Operation(summary = "获取到期证件列表（条件+分页）",
            description = "按关键字、到期时间范围、所属模块、证件类型、到期状态筛选")
    @PostMapping("/page")
    @Override
    public JsonVO<PageDTO<CertificateListVO>> queryCertificatePage(
            @Valid @RequestBody CertificatePageQuery query) {
        return JsonVO.success(certificateService.queryCertificatePage(query));
    }

    @Operation(summary = "获取到期时间设置",
            description = "返回各证件类型当前配置的提前提醒天数")
    @GetMapping("/reminder-time")
    @Override
    public JsonVO<CertificateReminderSettingVO> queryReminderTime() {
        return JsonVO.success(certificateService.queryReminderTime());
    }

    @Operation(summary = "修改到期时间设置",
            description = "批量保存各证件类型的提前提醒天数")
    @PutMapping("/reminder-time")
    @Override
    public JsonVO<String> modifyReminderTime(@RequestBody @Valid CertificateReminderSettingDTO setting) {
        if (!certificateService.modifyReminderTime(setting)) {
            return JsonVO.fail("到期提醒设置保存失败");
        }
        return JsonVO.success("到期提醒设置保存成功");
    }
}
