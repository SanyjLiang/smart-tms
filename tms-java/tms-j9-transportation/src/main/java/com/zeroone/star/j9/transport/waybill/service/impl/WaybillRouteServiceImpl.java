package com.zeroone.star.j9.transport.waybill.service.impl;

import com.baomidou.mybatisplus.core.toolkit.IdWorker;
import com.zeroone.star.j9.transport.waybill.entity.WaybillDO;
import com.zeroone.star.j9.transport.waybill.entity.WaybillPathDO;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillMapper;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillRouteMapper;
import com.zeroone.star.j9.transport.waybill.service.WaybillRouteService;
import com.zeroone.star.j9.transport.waybill.service.support.WaybillAccessSupport;
import com.zeroone.star.project.dto.j9.waybill.ModifyRouteDTO;
import com.zeroone.star.project.dto.j9.waybill.UploadReceiptDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.exception.BusinessException;
import com.zeroone.star.project.query.j9.waybill.WaybillPathQuery;
import com.zeroone.star.project.vo.j9.waybill.ModifyRouteVO;
import com.zeroone.star.project.vo.j9.waybill.UploadReceiptVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillPathInfoVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillPathVO;
import lombok.RequiredArgsConstructor;
import org.springframework.beans.BeanUtils;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/** 运单回单与路线业务；由Controller与DTO完成参数校验。 */
@Service
@RequiredArgsConstructor
public class WaybillRouteServiceImpl implements WaybillRouteService {
    private final WaybillMapper waybillMapper;
    private final WaybillRouteMapper pathMapper;
    private final WaybillAccessSupport access;

    @Override
    @Transactional(rollbackFor = Exception.class)
    public UploadReceiptVO uploadReceipt(UploadReceiptDTO dto) {
        WaybillDO waybill = access.lockWaybill(dto.getWaybillId());
        WaybillAccessSupport.requireStatus(waybill, List.of(10, 20, 30), "当前运单状态不允许上传回单");
        // 相同附件重复提交直接返回，避免依赖驱动对未变更行的计数方式。
        if (!Objects.equals(dto.getReceiptAttachment(), waybill.getReceiptAttachment())) {
            WaybillAccessSupport.requireUpdated(waybillMapper.updateReceipt(waybill.getWaybillId(), waybill.getEnterpriseId(),
                    dto.getReceiptAttachment()));
        }
        UploadReceiptVO result = new UploadReceiptVO();
        result.setWaybillId(waybill.getWaybillId());
        result.setReceiptAttachment(dto.getReceiptAttachment());
        return result;
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public ModifyRouteVO modifyRoute(ModifyRouteDTO dto) {
        WaybillDO waybill = access.lockWaybill(dto.getWaybillId());
        WaybillAccessSupport.requireStatus(waybill, List.of(10, 20), "仅待接单或运输中的运单可以修改路线");
        if (!Objects.equals(dto.getRouteName(), waybill.getRouteName())
                || !Objects.equals(dto.getDistance(), waybill.getDistance())) {
            WaybillAccessSupport.requireUpdated(waybillMapper.updateRoute(waybill.getWaybillId(), waybill.getEnterpriseId(),
                    dto.getRouteName(), dto.getDistance()));
        }
        String waybillId = waybill.getWaybillId().toString();
        List<WaybillPathDO> paths = new ArrayList<>(dto.getPathList().size());
        for (int index = 0; index < dto.getPathList().size(); index++) {
            WaybillPathDO path = new WaybillPathDO();
            BeanUtils.copyProperties(dto.getPathList().get(index), path);
            // Snowflake主键按提交顺序生成；原表按主键读取，避免新增排序字段。
            path.setWaybillPathId(IdWorker.getId());
            path.setWaybillId(waybillId);
            paths.add(path);
        }
        // 主运单、旧地点删除、新地点批量写入共用事务，任意失败均回滚。
        pathMapper.deleteByWaybillId(waybillId);
        if (pathMapper.insertBatch(paths) != paths.size()) {
            throw new BusinessException(ResultStatus.FAIL, "路线地点写入不完整，请重试");
        }
        ModifyRouteVO result = new ModifyRouteVO();
        result.setWaybillId(waybill.getWaybillId());
        result.setRouteName(dto.getRouteName());
        result.setDistance(dto.getDistance());
        result.setPathList(pathMapper.selectByWaybillId(waybillId).stream().map(path -> {
            WaybillPathVO vo = new WaybillPathVO();
            BeanUtils.copyProperties(path, vo);
            return vo;
        }).toList());
        return result;
    }

    @Override
    public WaybillPathInfoVO getWaybillPathInfo(WaybillPathQuery query) {
        WaybillDO waybill = access.findWaybill(query.getWaybillId());
        WaybillPathInfoVO result = new WaybillPathInfoVO();
        result.setWaybillId(waybill.getWaybillId());
        result.setDistance(waybill.getDistance());
        result.setPathList(pathMapper.selectByWaybillId(waybill.getWaybillId().toString()).stream().map(path -> {
            WaybillPathVO vo = new WaybillPathVO();
            BeanUtils.copyProperties(path, vo);
            return vo;
        }).toList());
        return result;
    }
}
