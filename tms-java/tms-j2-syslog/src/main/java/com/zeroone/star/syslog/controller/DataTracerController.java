package com.zeroone.star.syslog.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.syslog.DataTracerDTO;
import com.zeroone.star.project.dto.j2.syslog.DataTracerQueryDTO;
import com.zeroone.star.project.j2.syslog.DataTracerApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.syslog.DataTracerDetailVO;
import com.zeroone.star.project.vo.j2.syslog.DataTracerVO;
import com.zeroone.star.syslog.service.IDataTracerService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import org.springdoc.core.annotations.ParameterObject;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RestController;
import org.springframework.web.bind.annotation.PathVariable;

/**
 * <p>
 * 描述：单据日志接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author PlanA
 * @version 1.0.0
 */
@RestController
@Tag(name = "DataTracer", description = "单据日志接口")
public class DataTracerController implements DataTracerApis {

    /**
     * 日志记录不存在的业务状态码
     */
    private static final int DATA_NOT_EXIST = 20001;

    @Resource
    IDataTracerService dataTracerService;

    @Operation(summary = "分页查询单据日志")
    @GetMapping("/data/tracer/log/query")
    @Override
    public JsonVO<PageDTO<DataTracerVO>> queryDataTracerLog(@ParameterObject DataTracerQueryDTO queryDTO) {
        return JsonVO.success(dataTracerService.listDataTracer(queryDTO));
    }

    @Operation(summary = "获取单据日志详情")
    @GetMapping("/data/tracer/extData/{dataTracerId}")
    @Override
    public JsonVO<DataTracerDetailVO> getDataTracerExtData(@PathVariable("dataTracerId") Long dataTracerId) {
        DataTracerDetailVO detail = dataTracerService.getDataTracerDetail(dataTracerId);
        if (detail == null) {
            return JsonVO.create(null, DATA_NOT_EXIST, "单据日志不存在");
        }
        return JsonVO.success(detail);
    }

    @Operation(summary = "新增单据操作日志")
    @PostMapping("/data/tracer/log/add")
    @Override
    public JsonVO<String> saveOperateRecord(@Valid @RequestBody DataTracerDTO dataTracerDTO) {
        dataTracerService.saveOperateRecord(dataTracerDTO);
        return JsonVO.success("ok");
    }
}
