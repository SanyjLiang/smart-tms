package com.zeroone.star.oilcard.service.impl;

import cn.hutool.core.util.StrUtil;
import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.oilcard.entity.EtcExcelImportForm;
import com.zeroone.star.oilcard.entity.TDriver;
import com.zeroone.star.oilcard.entity.TEtc;
import com.zeroone.star.oilcard.entity.TVehicle;
import com.zeroone.star.oilcard.service.MsEtcMapper;
import com.zeroone.star.oilcard.mapper.TDriverMapper;
import com.zeroone.star.oilcard.mapper.TEtcMapper;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.oilcard.mapper.TVehicleMapper;
import com.zeroone.star.oilcard.service.ITEtcService;
import com.zeroone.star.project.components.excel.ExcelReadListener;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.oil.etcm.EtcmAddDTO;
import com.zeroone.star.project.dto.j7.oil.etcm.EtcmDTO;
import com.zeroone.star.project.query.j7.oil.etcm.EtcmQuery;
import com.zeroone.star.project.vo.j7.oil.etcm.EtcmVO;
import jakarta.annotation.Resource;
import org.apache.fesod.sheet.FesodSheet;
import org.springframework.stereotype.Service;
import org.springframework.web.multipart.MultipartFile;


import java.io.IOException;
import java.io.InputStream;
import java.util.ArrayList;
import java.util.List;
import java.util.Set;
import java.util.stream.Collectors;

/**
 * <p>
 * ETC表 服务实现类
 * </p>
 *
 * @author hahaha
 * @since 2026-11-21
 */
@Service
public class TEtcServiceImpl extends ServiceImpl<TEtcMapper, TEtc> implements ITEtcService {

    @Resource
    MsEtcMapper msMapper;
    @Resource
    TEtcMapper tEtcMapper;
    @Resource
    TDriverMapper tDriverMapper;
    @Resource
    TVehicleMapper tVehicleMapper;
    @Resource
    UserHolder userHolder;
    @Override
    public PageDTO<EtcmVO> queryByPage(EtcmQuery query) {
        long current = Math.max(query.getPageIndex(), 1);
        long size = Math.max(query.getPageSize(), 10);
        Page<TEtc> page = new Page<>(current, size);
        Page<EtcmVO> result = tEtcMapper.queryByPage(page, query);
        return PageDTO.create(result);
    }

    @Override
    public Long saveTEtc(EtcmAddDTO dto) {
        TEtc tEtc = msMapper.EtcmAddDtoToTEtc(dto);
        tEtc.setEnterpriseId(2L);
        tEtc.setDeletedFlag(false);
        UserDTO currentUser = userHolder.getCurrentUser();
        tEtc.setCreateUserId(Long.valueOf(currentUser.getId())); // Changed from getCurrentUser to getCurrentUser
        // 校验一下数据库中有没有相同id
        if (tEtcMapper.selectOne(Wrappers.lambdaQuery(TEtc.class)
                .eq(TEtc::getEtcNo, tEtc.getEtcNo())
                .eq(TEtc::getDeletedFlag, false)) != null) {
            throw new RuntimeException("ETC卡号已存在");
        }

        tEtcMapper.insert(tEtc);

        return tEtc.getEtcId();
    }

    @Override
    public Long updateTEtc(EtcmDTO dto) {

        TEtc tEtc = msMapper.EtcmDtoToTEtc(dto);
        tEtc.setEnterpriseId(2L);
        tEtc.setDeletedFlag(false);
        tEtc.setUpdateUserId(Long.valueOf(userHolder.getCurrentUser().getId()));

        //校验号码是否重复
        if (tEtcMapper.selectOne(Wrappers.lambdaQuery(TEtc.class)
                .eq(TEtc::getEtcNo, tEtc.getEtcNo())
                .eq(TEtc::getDeletedFlag, false)) != null) {
            throw new RuntimeException("ETC卡号已存在");
        }
        tEtcMapper.updateById(tEtc);

        return tEtc.getEtcId();
    }

    //任何失败都要返回值

    @Override
    public String importExcel(MultipartFile file) throws IOException {
        ExcelReadListener<EtcExcelImportForm> listener = new ExcelReadListener<>();

        // ① 解析
        if (file == null || file.isEmpty()) {
            throw new IllegalArgumentException("请选择要导入的 Excel 文件");

        }
        List<EtcExcelImportForm> rows;
        try (InputStream in = file.getInputStream()) {
            FesodSheet.read(in, EtcExcelImportForm.class, listener).doReadAll();
            rows = listener.getDataList();
        } catch (Exception e) {
            throw new IllegalArgumentException("Excel 解析失败，请使用导入模板（.xlsx）");
        }
        if (rows == null || rows.isEmpty()) {
            throw new IllegalArgumentException("没有需要导入的数据");
        }

        // ② 必填校验（带上行号，方便用户改）
        for (int i = 0; i < rows.size(); i++) {
            EtcExcelImportForm r = rows.get(i);
            if (StrUtil.isBlank(r.getEtcNo()) || StrUtil.isBlank(r.getPassword())) {
                throw new IllegalArgumentException("第 " + (i + 2) + " 行：ETC卡号、密码不能为空");
            }
        }

        // ③ 清理空格
        for (EtcExcelImportForm r : rows) {
            r.setEtcNo(StrUtil.trim(r.getEtcNo()));
            r.setPassword(StrUtil.trim(r.getPassword()));
            r.setDriverName(StrUtil.trim(r.getDriverName()));
            r.setDriverTelephone(StrUtil.trim(r.getDriverTelephone()));
            r.setVehicleNumber(StrUtil.trim(r.getVehicleNumber()));
            r.setDisabledFlag(StrUtil.trim(r.getDisabledFlag()));
        }

        // ④ Excel 内部重复
        Set<String> etcNos = rows.stream()
                .map(EtcExcelImportForm::getEtcNo)
                .collect(Collectors.toSet());
        if (etcNos.size() != rows.size()) {
            throw new IllegalArgumentException("Excel 中存在重复的 ETC 卡号");
        }

        // ⑤ 数据库中已存在（一次 in 查询，别在循环里查）
        List<TEtc> exists = list(Wrappers.lambdaQuery(TEtc.class)
                .in(TEtc::getEtcNo, etcNos)
                .eq(TEtc::getDeletedFlag, false));
        if (!exists.isEmpty()) {
            String dup = exists.stream().map(TEtc::getEtcNo).collect(Collectors.joining(","));
            throw new IllegalArgumentException("ETC卡号【" + dup + "】已存在");
        }

        // ⑥ 构建实体 + 批量保存
        List<TEtc> toSave = new ArrayList<>(rows.size());
        for (EtcExcelImportForm r : rows) {
            TEtc e = new TEtc();
            e.setEtcNo(r.getEtcNo());
            e.setPassword(r.getPassword());
            if (r.getDriverName() != null)
                e.setUserId(getUserIdByDriverName(r.getDriverName()));
            e.setUserName(r.getDriverName()); // Changed from getUserName to getUserName
            if (r.getVehicleNumber() != null)
                e.setUseVehicleId(getVehicleIdByVehicleName(r.getVehicleNumber()));
            e.setRemark(r.getRemark());
            e.setDisabledFlag("禁用".equals(StrUtil.trim(r.getDisabledFlag())));
            e.setDeletedFlag(false);
            e.setEnterpriseId(2L);      // 同你现在新增里写死的值
            e.setCreateUserId(Long.valueOf(userHolder.getCurrentUser().getId()));
            toSave.add(e);
        }
        saveBatch(toSave);

        return "成功导入 " + toSave.size() + " 条";
    }
    //写两个通过司机和车辆的名字获取id的方法
    public Long getUserIdByDriverName(String driverName) {
        return tDriverMapper.selectOne(Wrappers.lambdaQuery(TDriver.class).eq(TDriver::getDriverName, driverName)).getDriverId();
    }

    public Long getVehicleIdByVehicleName(String vehicleName) {
        return tVehicleMapper.selectOne(Wrappers.lambdaQuery(TVehicle.class).eq(TVehicle::getVehicleNumber, vehicleName)).getVehicleId();
    }
}



