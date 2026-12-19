package com.zeroone.star.project.j7.oil.oilm;

import com.zeroone.star.project.dto.j7.oil.oilm.SlaveOilCardImportDTO;
import com.zeroone.star.project.query.j7.oil.oilm.OilCardExportQuery;
import com.zeroone.star.project.vo.JsonVO;
import jakarta.servlet.http.HttpServletResponse;
import org.springframework.web.multipart.MultipartFile;

import java.io.IOException;

/**
 * 油卡管理的 Excel 导入和导出接口。
 */
public interface OilCardExcelApis {

    void exportOilCards(OilCardExportQuery query, HttpServletResponse response) throws IOException;

    void exportMasterOilCards(OilCardExportQuery query, HttpServletResponse response) throws IOException;

    JsonVO<Integer> importSlaveOilCards(SlaveOilCardImportDTO options, MultipartFile uploadFile);
}
