package com.zeroone.star.tmsap.service.GetPayListServices;

import cn.hutool.core.collection.ListUtil;
import cn.hutool.core.date.DateTime;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.components.excel.ExcelComponent;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.query.j5.ap.straw.OrderQuery;
import com.zeroone.star.tmsap.entity.TPayOrder;
import com.zeroone.star.tmsap.mapper.strawmapper.ExportOrderMapper;
import jakarta.annotation.Resource;
import lombok.SneakyThrows;
import org.springframework.http.HttpHeaders;
import org.springframework.http.HttpStatus;
import org.springframework.http.MediaType;
import org.springframework.http.ResponseEntity;
import org.springframework.stereotype.Service;

import java.io.ByteArrayOutputStream;
import java.util.List;

@Service
public class ExportOrderService extends ServiceImpl<ExportOrderMapper, TPayOrder> {
    @Resource
    private ExcelComponent excel;
    @Resource
    private UserHolder userHolder;

    /**
     * 导出付款单
     * @param query 查询参数
     * @return 响应体，包含导出的付款单数据
     */
    @SneakyThrows
    public ResponseEntity<byte[]> export(OrderQuery query) {
        //根据query中  auditByMeFlag  构造查询条件
        String userId = null;
        if(query.getAuditByMeFlag() != null){
            userId = userHolder.getCurrentUser().getId();
        }
        //TODO 构造“待我审核”条件
        //TODO sql语句添加 order by 部分
        //传入查询参数，查询数据
        Long id = userId == null? null: Long.valueOf(userId);
        List<TPayOrder> list = baseMapper.exportQuery(query, id);
        // 导出到输出流
        ByteArrayOutputStream out = new ByteArrayOutputStream();
        excel.export("sheet1", out, TPayOrder.class, list != null ? list : ListUtil.empty());
        byte[] bytes = out.toByteArray();
        out.close();
        // 构建响应头
        HttpHeaders headers = new HttpHeaders();
        String filename = "format-" + DateTime.now().toString("yyyyMMddHHmmss") + ".xlsx";
        headers.setContentDispositionFormData("attachment", filename);
        headers.setContentType(MediaType.APPLICATION_OCTET_STREAM);
        return new ResponseEntity<>(bytes, headers, HttpStatus.CREATED);
    }
}
