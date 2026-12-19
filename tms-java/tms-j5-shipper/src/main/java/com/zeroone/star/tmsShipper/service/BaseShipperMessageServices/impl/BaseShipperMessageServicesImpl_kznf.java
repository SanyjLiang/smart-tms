package com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.impl;

import com.baomidou.mybatisplus.core.conditions.update.LambdaUpdateWrapper;
import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.components.excel.ExcelComponent;
import com.zeroone.star.project.components.fastdfs.FastDfsClientComponent;
import com.zeroone.star.project.components.fastdfs.FastDfsFileInfo;
import com.zeroone.star.project.dto.j5.shipper.ShipperBatchAuditDTO;
import com.zeroone.star.project.vo.j5.shipper.ShipperExportVO;
import com.zeroone.star.tmsShipper.entity.TShipper_kznf;
import com.zeroone.star.tmsShipper.mapper.TShipperMapper_kznf;
import com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.IBaseShipperMessageService_kznf;
import jakarta.annotation.Resource;
import lombok.extern.slf4j.Slf4j;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.CollectionUtils;
import org.springframework.util.StringUtils;

import java.io.File;
import java.time.LocalDateTime;
import java.util.Collections;
import java.util.List;
import java.util.Objects;
import java.util.stream.Collectors;

/**
 * <p>
 * 描述：货主批量审核、批量删除、导出业务实现
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j5-kznf
 * @version 1.0.0
 */
@Slf4j
@Service
public class BaseShipperMessageServicesImpl_kznf
        extends ServiceImpl<TShipperMapper_kznf, TShipper_kznf>
        implements IBaseShipperMessageService_kznf {

    /** 待审核 */
    private static final Integer AUDIT_PENDING = 1;
    /** 审核通过 */
    private static final Integer AUDIT_PASS = 2;
    /** 审核驳回 */
    private static final Integer AUDIT_REJECT = 3;

    private static final String SHEET_NAME = "货主列表";
    private static final String EXCEL_SUFFIX = "xlsx";

    @Resource
    private ExcelComponent excelComponent;

    @Resource
    private FastDfsClientComponent fastDfsClientComponent;

    @Value("${fastdfs.nginx-servers:}")
    private String nginxServers;

    /**
     * 审核货主
     */
    @Override
    @Transactional(rollbackFor = Exception.class)
    public Integer auditShippers(ShipperBatchAuditDTO auditDTO) {
        if (auditDTO == null) {
            throw new IllegalArgumentException("请选择需要审核的货主");
        }
        List<Long> shipperIdList = distinctIds(auditDTO.getShipperIdList());
        if (shipperIdList.isEmpty()) {
            throw new IllegalArgumentException("请选择需要审核的货主");
        }
        Integer auditStatus = auditDTO.getAuditStatus();
        if (!AUDIT_PASS.equals(auditStatus) && !AUDIT_REJECT.equals(auditStatus)) {
            throw new IllegalArgumentException("审核状态只能传入2审核通过或3审核驳回");
        }

        // 只更新待审核且未删除的记录，已审核的货主自动跳过，既保证幂等也避免覆盖他人的审核结果
        LambdaUpdateWrapper<TShipper_kznf> wrapper = Wrappers.<TShipper_kznf>lambdaUpdate()
                .in(TShipper_kznf::getShipperId, shipperIdList)
                .eq(TShipper_kznf::getAuditStatus, AUDIT_PENDING)
                .eq(TShipper_kznf::getDeletedFlag, 0)
                .set(TShipper_kznf::getAuditStatus, auditStatus)
                .set(TShipper_kznf::getAuditRemark, auditDTO.getAuditRemark())
                .set(TShipper_kznf::getUpdateTime, LocalDateTime.now());

        int affected = baseMapper.update(null, wrapper);
        log.info("批量审核货主，提交 {} 条，实际审核 {} 条，审核状态 {}", shipperIdList.size(), affected, auditStatus);
        return affected;
    }

    /**
     * 删除货主
     */
    @Override
    @Transactional(rollbackFor = Exception.class)
    public Integer removeShippers(List<Long> shipperIdList) {
        List<Long> ids = distinctIds(shipperIdList);
        if (ids.isEmpty()) {
            throw new IllegalArgumentException("请选择需要删除的货主");
        }

        int affected = baseMapper.delete(Wrappers.<TShipper_kznf>lambdaQuery()
                .in(TShipper_kznf::getShipperId, ids));
        if (affected <= 0) {
            return 0;
        }

        baseMapper.removeContacts(ids);
        baseMapper.removeInvoices(ids);
        baseMapper.removeMailAddresses(ids);
        baseMapper.removePaymentWays(ids);
        // 业务关系表没有 deleted_flag，只能物理清理，否则会残留数据并影响唯一键
        baseMapper.purgeShipperTypes(ids);

        log.info("批量删除货主，提交 {} 条，实际删除 {} 条", ids.size(), affected);
        return affected;
    }

    /**
     * 导出全部货主
     */
    @Override
    public String exportShippers() {
        List<ShipperExportVO> rows = baseMapper.selectExportList();
        if (rows == null) {
            rows = Collections.emptyList();
        }

        File tempFile = null;
        try {
            tempFile = File.createTempFile("shipper-export-", "." + EXCEL_SUFFIX);
            excelComponent.export(tempFile.getAbsolutePath(), SHEET_NAME, ShipperExportVO.class, rows);

            FastDfsFileInfo fileInfo = fastDfsClientComponent.uploadFile(tempFile.getAbsolutePath(), EXCEL_SUFFIX);
            if (fileInfo == null) {
                throw new IllegalStateException("导出文件上传失败");
            }
            if (!StringUtils.hasText(nginxServers)) {
                throw new IllegalStateException("未配置 fastdfs.nginx-servers");
            }
            String urlPrefix = nginxServers.startsWith("http") ? nginxServers : "http://" + nginxServers;
            String url = fastDfsClientComponent.fetchUrl(fileInfo, urlPrefix, true);
            if (!StringUtils.hasText(url)) {
                throw new IllegalStateException("获取导出文件下载地址失败");
            }

            log.info("货主导出成功，导出行数 {}", rows.size());
            return url;
        } catch (Exception e) {
            log.error("货主导出失败，导出行数 {}", rows.size(), e);
            throw new IllegalStateException("货主导出失败，请稍后重试", e);
        } finally {
            if (tempFile != null && tempFile.exists() && !tempFile.delete()) {
                log.warn("导出临时文件删除失败：{}", tempFile.getAbsolutePath());
            }
        }
    }

    /**
     * 过滤 null 并去重，避免 IN 条件出现重复值
     *
     * @param ids 原始ID集合
     * @return 去重后的ID集合
     */
    private static List<Long> distinctIds(List<Long> ids) {
        if (CollectionUtils.isEmpty(ids)) {
            return Collections.emptyList();
        }
        return ids.stream().filter(Objects::nonNull).distinct().collect(Collectors.toList());
    }
}