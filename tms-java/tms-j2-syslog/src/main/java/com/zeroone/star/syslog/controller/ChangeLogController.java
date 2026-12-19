package com.zeroone.star.syslog.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sl.cl.ChangeLogAddDTO;
import com.zeroone.star.project.dto.j2.sl.cl.ChangeLogModifyDTO;
import com.zeroone.star.project.j2.sl.cl.ChangeLogApis;
import com.zeroone.star.project.query.j2.sl.cl.ChangeLogQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.sl.cl.ChangeLogVO;
import com.zeroone.star.syslog.service.IChangeLogService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.enums.ParameterIn;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestParam;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 更新日志控制器
 * </p>
 *
 * @author 你的名字
 * @since 2026-11-21
 */
@RestController
@Tag(name = "更新日志")
@Validated
public class ChangeLogController implements ChangeLogApis {

    @Resource
    IChangeLogService service;

    @GetMapping("changelog/query-all")
    @Operation(summary = "获取更新日志列表（条件+分页）")
    @Override
    public JsonVO<PageDTO<ChangeLogVO>> queryChangeLog(@Validated ChangeLogQuery condition) {
        return JsonVO.success(service.listAll(condition));
    }

    @GetMapping("changelog/query-one")
    @Operation(summary = "获取更新日志详情")
    @Parameter(name = "changeLogId", description = "更新日志ID", in = ParameterIn.QUERY, example = "1847362512345678901")
    @Override
    public JsonVO<ChangeLogVO> queryChangeLogDetail(@RequestParam("changeLogId") Long changeLogId) {
        return JsonVO.success(service.getDetail(changeLogId));
    }

    @PostMapping("changelog/add")
    @Operation(summary = "新增更新日志")
    @Override
    public JsonVO<String> addChangeLog(@Validated @RequestBody ChangeLogAddDTO dto) {
        if (service.addChangeLog(dto)) {
            return JsonVO.success("新增成功");
        }
        return JsonVO.fail(null);
    }

    @PutMapping("changelog/modify")
    @Operation(summary = "修改更新日志")
    @Override
    public JsonVO<String> modifyChangeLog(@Validated @RequestBody ChangeLogModifyDTO dto) {
        if (service.modifyChangeLog(dto)) {
            return JsonVO.success("修改成功");
        }
        return JsonVO.fail(null);
    }
}
